# tools/

*(Español: [README.es.md](README.es.md))*

Run them in this order, as [`../docs/INSTALL.md`](../docs/INSTALL.md) says:

| | |
|---|---|
| `preparar.ps1` | Downloads the game's code and SDL3 for the console, and puts our changes in them |
| `compilar.ps1` | Builds SDL3 and the game. If you change something, run it again: it takes less than a minute |
| `empaquetar.ps1 -Version 1.0.0.0` | Packages it with your ROMs and signs it with your certificate. With `-Semilla`, a minimal package, for a console that says there is no room |

These are the ones they use, and they are not run on their own:

| | |
|---|---|
| `comun.ps1` | What the other three share |
| `imagenes.ps1` | Draws the images that are missing from the package |

There is no path to edit: everything goes in the folder that contains this repository. Each step leaves everything it says in
`registros\`, next to it.

⚠ What you change by hand in `juego\` or in `sdl\` is lost when this recipe changes: `preparar.ps1` puts them back as they come.

`-Version` has to go up with every package. The console will not replace an installed package with another one carrying the same version,
and the failure looks like the new build is broken.
