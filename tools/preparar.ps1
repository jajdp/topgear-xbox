# Trae el código del juego y SDL3 para la consola, en las versiones con las que está probado, y les pone los cambios de esta receta.
# Se puede repetir: lo que ya está se queda como está, y si la receta ha cambiado, pone los cambios nuevos. No baja ninguna ROM.
#
# ⚠ Lo que cambies a mano en juego\ o en sdl\ se pierde cuando la receta cambia.
. (Join-Path $PSScriptRoot 'comun.ps1')
if (-not (Get-Command git -EA SilentlyContinue)) { throw 'Falta Git: https://git-scm.com/downloads/win' }
$env:GIT_TERMINAL_PROMPT = '0'             # si una dirección ya no existe, que falle en vez de pedir una contraseña

# Un proyecto de otros en un commit exacto, sin su historia y con los renglones tal como los publica su autor, y encima los
# parches de esta receta, en orden.
function Get-Proyecto([string]$nombre, [string]$destino, [string]$url, [string]$commit, [string[]]$parches) {
    $parches = @($parches | ForEach-Object { Join-Path $repo "patches\$_" })
    $receta = (@($commit) + @($parches | ForEach-Object { (Get-FileHash -LiteralPath $_ -Algorithm SHA256).Hash })) -join ' '
    $marca = Join-Path $destino '.git\receta.txt'           # lo que lleva puesto; se escribe lo último
    if ((Test-Path -LiteralPath $marca) -and (Get-Content -LiteralPath $marca -Raw).Trim() -eq $receta) {
        Write-Host "== $nombre ya estaba" -ForegroundColor Cyan; return
    }
    Invoke-Paso "preparar-$nombre" {
        if (-not (Test-Path -LiteralPath "$destino\.git")) { & git init -q $destino }
        & git -C $destino config core.autocrlf false
        & git -C $destino config core.eol lf
        & git -C $destino cat-file -e "$commit^{commit}"
        if ($LASTEXITCODE) { & git -C $destino fetch -q --depth 1 $url $commit }
        if ($LASTEXITCODE -eq 0) { & git -C $destino reset -q --hard $commit }
        foreach ($p in $parches) { if ($LASTEXITCODE -eq 0) { & git -C $destino apply --index --whitespace=nowarn $p } }
    }
    Set-Content -LiteralPath $marca -Value $receta -Encoding ascii
}

# La 2.4.0
Get-Proyecto 'juego' $juego 'https://github.com/thebradshaw/topgear-pc' '64c69beeaec27b991161cbab71bfe5ea52881490' `
    '01-fibers.patch', '02-spanish.patch', '03-fast-forward.patch', '04-console.patch', '05-auto-save.patch', `
    '06-top-gear-3000-dsp4.patch', '07-top-gear-3000-auto-save.patch', '08-top-gear-3000-pause.patch'
# La 3.4.16
Get-Proyecto 'sdl3' $sdl 'https://github.com/XboxEmulationHub/SDL3-uwp' 'ddd5d4f99a26ac95d4620ccf489c07fcf5f08636' '09-sdl3-uwp.patch'

New-Item -ItemType Directory -Force $roms | Out-Null
Write-Host "todo listo en $raiz. Tus ROM van en $roms." -ForegroundColor Green
