# Arma y firma lo que se instala en la consola: paquetes\TopGearXbox_<versión>_x64.msix
#   empaquetar.ps1 -Version 1.0.0.0
#   empaquetar.ps1 -Version 0.9.0.0 -Semilla     un paquete mínimo, que solo hace falta si la consola dice que no hay sitio
#                                                la primera vez (docs\INSTALL)
#
# Lleva dentro las ROM que haya en roms\. Si no hay ninguna, también vale: se copian después a la consola, con su portal.
# La versión tiene que subir en cada paquete nuevo: la consola no cambia uno por otro que lleve la misma, ni una más baja.
# ⚠ Con tus ROM dentro, el paquete es para tus consolas, y no se comparte.
param(
    [Parameter(Mandatory)][ValidatePattern('^\d+\.\d+\.\d+\.\d+$')][string]$Version,
    # El certificado de firma: su asunto («CN=...») o su huella. Si solo tienes uno, no hace falta decirlo.
    [string]$Certificado,
    [switch]$Semilla
)
. (Join-Path $PSScriptRoot 'comun.ps1')
foreach ($n in 'topgear.exe', 'topgear.dll', 'SDL3.dll', 'semilla.exe') { Confirm-Ruta "$compilado\$n" 'Falta el juego compilado: ejecuta antes compilar.ps1.' }
Import-VisualStudio

# --- con qué se firma ------------------------------------------------------------------------------------------------
$mios = @(Get-ChildItem Cert:\CurrentUser\My -CodeSigningCert | Where-Object { $_.HasPrivateKey -and $_.NotAfter -gt (Get-Date) })
if ($Certificado) { $mios = @($mios | Where-Object { $_.Subject -eq $Certificado -or $_.Thumbprint -eq $Certificado }) }
if ($mios.Count -eq 0) { throw 'No hay ningún certificado con el que firmar. La guía de instalación dice cómo se crea uno.' }
if ($mios.Count -gt 1) {
    $mios | ForEach-Object { Write-Host "   $($_.Subject)   $($_.Thumbprint)" }
    throw 'Hay varios certificados de firma: elige uno con -Certificado «CN=...» o con su huella.'
}
$cert = $mios[0]

# --- el montaje ------------------------------------------------------------------------------------------------------
$x = New-Object Xml.XmlDocument
$x.PreserveWhitespace = $true
$x.LoadXml([IO.File]::ReadAllText("$repo\package\Package.appxmanifest"))
$x.Package.Identity.Version = $Version
$x.Package.Identity.Publisher = $cert.Subject
$nombre = "$($x.Package.Identity.Name)_${Version}_x64" + $(if ($Semilla) { '-semilla' })
$montaje = Join-Path $paquetes "montaje\$nombre"
if (Test-Path -LiteralPath $montaje) { Remove-Item -LiteralPath $montaje -Recurse -Force }      # nada de la vez anterior
New-Item -ItemType Directory -Force "$montaje\Mosaicos" | Out-Null

# Las imágenes: las tuyas, si las hay, y las que falten, dibujadas.
if (Test-Path -LiteralPath "$repo\package\Mosaicos") { Copy-Item -Path "$repo\package\Mosaicos\*.png" -Destination "$montaje\Mosaicos" -Force }
Invoke-Paso 'empaquetar-1-imagenes' { & (Join-Path $PSScriptRoot 'imagenes.ps1') -Paquete $montaje }
# Alrededor de la pantalla de carga, su mismo color: así no se nota dónde acaba la imagen.
$x.Package.Applications.Application.VisualElements.SplashScreen.BackgroundColor = [IO.File]::ReadAllText("$registros\color-de-la-carga.txt").Trim()
$x.Save("$montaje\AppxManifest.xml")

if ($Semilla) {
    Copy-Item -LiteralPath "$compilado\semilla.exe" -Destination "$montaje\topgear.exe"
} else {
    Copy-Item -LiteralPath "$compilado\topgear.exe", "$compilado\topgear.dll", "$compilado\SDL3.dll" -Destination $montaje
    Copy-Item -LiteralPath "$repo\LICENSE" -Destination "$montaje\LICENSE.txt"
    Copy-Item -LiteralPath "$repo\package\iniciales" -Destination $montaje -Recurse              # los ajustes de la primera vez

    # Tus ROM, reconocidas por su SHA-256, que es como las reconoce el juego: el nombre del archivo da igual, y que lleve o no la
    # cabecera de 512 bytes que ponen algunos copiadores, también.
    $juegos = @{
        'CA9889F17F184B3D99A2EAAA82AF73E366F03ED00313FDD369E5E023B208E788' = 'Top Gear'
        '76B2702C4BE8B668C1017F2817C280283C275EAA41535BF6FFA2B8D2220B68C6' = 'Top Gear 2'
        '6BE49983976564F1FD9EFF2F14F5BB41D3A0FF48573E39318088ECCE286ACA62' = 'Top Gear 3000'
    }
    New-Item -ItemType Directory -Force "$montaje\roms" | Out-Null
    $van = @()
    foreach ($rom in @(Get-ChildItem -Path "$roms\*" -File -Include *.sfc, *.smc -EA SilentlyContinue)) {
        $datos = [IO.File]::ReadAllBytes($rom.FullName)
        $desde = if ($datos.Length % 1024 -eq 512) { 512 } else { 0 }
        $huella = [BitConverter]::ToString([Security.Cryptography.SHA256]::Create().ComputeHash($datos, $desde, $datos.Length - $desde)) -replace '-'
        $cual = $juegos[$huella]
        if (-not $cual) { Write-Warning "$($rom.Name) no es ninguna de las tres que admite el juego: no va en el paquete (docs\DEPENDENCIES)."; continue }
        Copy-Item -LiteralPath $rom.FullName -Destination "$montaje\roms\$cual.sfc" -Force
        $van += $cual
    }
    $van = @($van | Sort-Object -Unique)
    if ($van) { Write-Host "   con $($van -join ', ')" }
    else {
        Set-Content -LiteralPath "$montaje\roms\vacia.txt" -Value 'Sin ROM: se copian a LocalState, con el portal de la consola.' -Encoding utf8
        Write-Warning "No hay ninguna ROM en ${roms}: el paquete va sin juegos, y se copian después con el portal de la consola (docs\INSTALL)."
    }
}

# --- empaquetar y firmar ---------------------------------------------------------------------------------------------
$msix = Join-Path $paquetes "$nombre.msix"
Invoke-Paso 'empaquetar-2-paquete' { & makeappx pack /o /d $montaje /p $msix }
Invoke-Paso 'empaquetar-3-firma' { & signtool sign /fd SHA256 /sha1 $cert.Thumbprint $msix }
# Las bibliotecas de C++ de Microsoft, que el paquete pide aparte: vienen con Visual Studio.
$vclibs = Join-Path $env:ExtensionSdkDir 'Microsoft.VCLibs\14.0\Appx\Retail\x64\Microsoft.VCLibs.x64.14.00.appx'
Confirm-Ruta $vclibs 'Es la biblioteca que el paquete necesita, y tendría que venir con Visual Studio.'
Copy-Item -LiteralPath $vclibs -Destination $paquetes -Force
Write-Host ('listo: {0}  ({1:N1} MB), firmado por {2}' -f $msix, ((Get-Item -LiteralPath $msix).Length / 1MB), $cert.Subject) -ForegroundColor Green
Write-Host "       con lo que necesita al lado: $(Split-Path -Leaf $vclibs)" -ForegroundColor Green
