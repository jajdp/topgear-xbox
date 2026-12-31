# Compila SDL3 y el juego para la consola: compilado\topgear.exe, topgear.dll y SDL3.dll
# Se puede repetir las veces que haga falta. SDL3 solo se vuelve a compilar si cambia; el juego, siempre entero: es menos de un minuto.
. (Join-Path $PSScriptRoot 'comun.ps1')
Confirm-Ruta "$juego\.git\receta.txt" 'Falta el código del juego, o está a medias: ejecuta preparar.ps1.'
Confirm-Ruta "$sdl\.git\receta.txt" 'Falta SDL3, o está a medias: ejecuta preparar.ps1.'
Import-VisualStudio
$obj = Join-Path $compilado 'obj'
New-Item -ItemType Directory -Force "$obj\gen" | Out-Null

# --- SDL3 -------------------------------------------------------------------------------------------------------------
Invoke-Paso 'compilar-1-sdl3' {
    & msbuild "$sdl\VisualC-WinRT\SDL-UWP.vcxproj" /nologo /v:minimal /m /p:Configuration=Release /p:Platform=x64 `
        /p:PlatformToolset=v143 "/p:WindowsTargetPlatformVersion=$($env:WindowsSDKVersion.TrimEnd('\'))"
}
$sdlSale = "$sdl\VisualC-WinRT\x64\Release\SDL-UWP"
Confirm-Ruta "$sdlSale\SDL3.lib" 'La compilación no la ha dejado.'
Copy-Item -LiteralPath "$sdlSale\SDL3.dll" -Destination $compilado -Force

# --- los logotipos del lanzador, dentro del programa: lo que en el PC hace cmake\bin2h.cmake del juego ----------------------
foreach ($n in '', '2', '3') {
    $bytes = '0x' + ([BitConverter]::ToString([IO.File]::ReadAllBytes("$juego\assets\logo$n.bmp")) -replace '-', ',0x')
    $bytes = $bytes -replace '((?:0x..,){32})', "`$1`n"
    [IO.File]::WriteAllText("$obj\gen\launcher_logo$n.h", "static const unsigned char kLogo${n}Bmp[] = {`n$bytes`n};`n")
}

# --- el juego ----------------------------------------------------------------------------------------------------------
# Cada orden se escribe entera en un archivo, <nombre>.rsp, y se dan todas seguidas al final: a la primera que falle, se para.
$ordenes = New-Object Collections.ArrayList
$utf8 = New-Object Text.UTF8Encoding $false

function Add-Compilar([string]$nombre, [string]$con, [string[]]$archivos, [string[]]$opciones) {
    New-Item -ItemType Directory -Force "$obj\$nombre" | Out-Null
    $renglones = @('/nologo /c /MP /MD /O2 /utf-8 /sdl- /DNDEBUG /D_CRT_SECURE_NO_WARNINGS /DWINAPI_FAMILY=WINAPI_FAMILY_APP',
        "/Fo$obj\$nombre\", "/I$juego\src", "/I$juego\third_party\lakesnes", "/I$sdl\include", "/I$repo\src") + $opciones + $archivos
    [IO.File]::WriteAllLines("$obj\$nombre.rsp", [string[]]$renglones, $utf8)
    [void]$ordenes.Add(@{ Nombre = $nombre; Con = $con })
    foreach ($a in $archivos) { "$obj\$nombre\$([IO.Path]::GetFileNameWithoutExtension($a)).obj" }
}
function Add-Enlazar([string]$que, [string[]]$objetos, [string[]]$opciones) {
    $mapa = "$compilado\$($que -replace '\.', '-').map"
    $renglones = @('/nologo /machine:x64 /subsystem:windows,10.0 /appcontainer /dynamicbase /nxcompat /opt:ref /opt:icf /incremental:no',
        "/out:$compilado\$que", "/map:$mapa") + $opciones + $objetos
    [IO.File]::WriteAllLines("$obj\$que.rsp", [string[]]$renglones, $utf8)
    [void]$ordenes.Add(@{ Nombre = $que; Con = 'link.exe' })
}
function Get-Fuentes([string]$carpeta) {
    $r = [string[]]@(Get-ChildItem -Path "$juego\$carpeta\*.c" | ForEach-Object { $_.FullName })
    [Array]::Sort($r, [StringComparer]::Ordinal)            # el mismo orden en cualquier PC: así sale siempre el mismo programa
    $r
}

# El juego y el emulador, con clang: las mismas imágenes que con cl, y un 27 % menos de trabajo por cada una. Lo que habla con la
# consola, con cl, que es quien entiende sus cabeceras.
$clang = Join-Path $env:VCINSTALLDIR 'Tools\Llvm\x64\bin\clang-cl.exe'
$c   = '/std:c11', '/w'
$uwp = '/std:c11', '/W3', "/FI$repo\src\uwp.h", "/I$obj\gen"
$comunes = @(Add-Compilar 'comunes' 'cl.exe' @('rom.c', 'sha256.c' | ForEach-Object { "$juego\src\$_" }) $c)
$partida = @(Add-Compilar 'nucleo' $clang @('coverage.c', 'fiber.c', 'game.c', 'input_script.c', 'lockstep.c', 'wheel.c' | ForEach-Object { "$juego\src\$_" }) $c)
foreach ($n in 'port', 'port2', 'port3') { $partida += @(Add-Compilar $n $clang (Get-Fuentes "src\$n") $c) }
$partida += @(Add-Compilar 'lakesnes' $clang (Get-Fuentes 'third_party\lakesnes') $c)
$partida += @(Add-Compilar 'principal' 'cl.exe' "$juego\src\main.c" ($uwp + '/Dmain=tg_game_main'))
$entrada  = @(Add-Compilar 'lanzador' 'cl.exe' "$juego\src\launcher.c" ($uwp + '/Dmain=tg_launcher_main'))
$entrada += @(Add-Compilar 'entrada' 'cl.exe' "$repo\src\main.cpp" @('/std:c++20', '/W3', '/EHsc', '/permissive-'))
$semilla  = @(Add-Compilar 'semilla' 'cl.exe' "$repo\src\semilla.c" @('/GS-'))

Add-Enlazar 'topgear.dll' ($partida + $comunes) @('/dll', '/export:tg_game_main', "$sdlSale\SDL3.lib", 'WindowsApp.lib')
Add-Enlazar 'topgear.exe' ($entrada + $comunes) @("$sdlSale\SDL3.lib", 'WindowsApp.lib')
Add-Enlazar 'semilla.exe' $semilla @('/nodefaultlib', '/entry:wWinMain')

Invoke-Paso 'compilar-2-juego' {
    foreach ($orden in $ordenes) {
        "--- $($orden.Nombre)"
        & $orden.Con "@$obj\$($orden.Nombre).rsp"
        if ($LASTEXITCODE) { return }
    }
}
$hay = @('topgear.exe', 'topgear.dll', 'SDL3.dll' | ForEach-Object {
    Confirm-Ruta "$compilado\$_" 'La compilación no lo ha dejado.'
    '{0} ({1:N1} MB)' -f $_, ((Get-Item -LiteralPath "$compilado\$_").Length / 1MB)
})
Write-Host "listo: $compilado, con $($hay -join ', ')" -ForegroundColor Green
