# Dependencias

*(English: [DEPENDENCIES.md](DEPENDENCIES.md))*

## Lo que traen los guiones, y en qué versión

`preparar.ps1` trae los dos en esos commits exactos.

| | Versión |
|---|---|
| [Top Gear PC](https://github.com/thebradshaw/topgear-pc), el código del juego | 2.4.0, commit `64c69bee`, del 2026-12-22. GPL-3.0; LakeSnes, que va dentro, MIT |
| [SDL3-uwp](https://github.com/XboxEmulationHub/SDL3-uwp), SDL3 para la consola | SDL 3.4.16, commit `ddd5d4f9`. zlib |

**Con otra versión del juego**, lo que puede no encajar son los parches, sobre todo `04-console.patch`: cambia el lanzador y el programa
principal. Aquí nadie lo ha probado.

## Lo que pones tú

| | |
|---|---|
| Visual Studio 2022 | Con **Desktop development with C++**, **Universal Windows Platform tools** y **C++ Clang Compiler for Windows**. De ahí salen los dos compiladores, las bibliotecas y las cabeceras de la consola, y `makeappx` y `signtool` |
| Git | Cualquier versión reciente |
| PowerShell | La **5.1** que trae Windows. Las órdenes llevan `-ExecutionPolicy Bypass` porque un Windows recién puesto no ejecuta guiones |
| Tus propias ROM | Las de abajo |
| Una Xbox | En **modo desarrollador**, con un perfil iniciado |

Se probó con Visual Studio 2022 17.14, su clang 19.1.5 y el SDK de Windows 10.0.26100.

## Las ROM que admite

La lista es del propio juego, y no admite ninguna otra: las americanas, tal como salen del cartucho. Da igual que lleven o no la cabecera de 512
bytes que ponen algunos copiadores.

| Juego | Tamaño | SHA-256 |
|---|---|---|
| *Top Gear (USA)* | 524.288 bytes | `ca9889f17f184b3d99a2eaaa82af73e366f03ed00313fdd369e5e023b208e788` |
| *Top Gear 2 (USA)* | 1.048.576 bytes | `76b2702c4be8b668c1017f2817c280283c275eaa41535bf6ffa2b8d2220b68c6` |
| *Top Gear 3000 (USA)* | 1.048.576 bytes | `6be49983976564f1fd9eff2f14f5bb41d3a0ff48573e39318088ecce286aca62` |

Para saber cuál es la tuya, en PowerShell: `Get-FileHash 'ruta de la ROM'`. Con cabecera, el resultado será otro.

*Top Gear 3000* llevaba un chip más en el cartucho, el DSP-4. El juego ya hace lo que hacía él, así que basta con su ROM.
