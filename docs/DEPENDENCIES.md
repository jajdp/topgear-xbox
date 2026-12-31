# Dependencies

*(Español: [DEPENDENCIES.es.md](DEPENDENCIES.es.md))*

## What the scripts bring, and in which version

`preparar.ps1` fetches both at those exact commits.

| | Version |
|---|---|
| [Top Gear PC](https://github.com/thebradshaw/topgear-pc), the game's code | 2.4.0, commit `64c69bee`, of 2026-12-22. GPL-3.0; LakeSnes, inside it, MIT |
| [SDL3-uwp](https://github.com/XboxEmulationHub/SDL3-uwp), SDL3 for the console | SDL 3.4.16, commit `ddd5d4f9`. zlib |

**With another version of the game**, what may not fit is the patches, `04-console.patch` above all: it changes the launcher and the main program.
Nobody has tried it here.

## What you bring

| | |
|---|---|
| Visual Studio 2022 | With **Desktop development with C++**, **Universal Windows Platform tools** and **C++ Clang Compiler for Windows**. The two compilers, the console's libraries and headers, `makeappx` and `signtool` come from there |
| Git | Any recent version |
| PowerShell | The **5.1** that comes with Windows. The commands carry `-ExecutionPolicy Bypass` because a fresh Windows does not run scripts |
| Your own ROMs | The ones below |
| An Xbox | In **Developer Mode**, with a profile signed in |

It was tried with Visual Studio 2022 17.14, its clang 19.1.5 and the Windows SDK 10.0.26100.

## The ROMs it takes

The list is the game's own, and it takes no other: the American ones, just as they come out of the cartridge. Having or not having the 512-byte
header that some copiers add makes no difference to it.

| Game | Size | SHA-256 |
|---|---|---|
| *Top Gear (USA)* | 524,288 bytes | `ca9889f17f184b3d99a2eaaa82af73e366f03ed00313fdd369e5e023b208e788` |
| *Top Gear 2 (USA)* | 1,048,576 bytes | `76b2702c4be8b668c1017f2817c280283c275eaa41535bf6ffa2b8d2220b68c6` |
| *Top Gear 3000 (USA)* | 1,048,576 bytes | `6be49983976564f1fd9eff2f14f5bb41d3a0ff48573e39318088ecce286aca62` |

To know which one yours is, in PowerShell: `Get-FileHash 'path of the ROM'`. With a header, the result is another one.

*Top Gear 3000* had one more chip in its cartridge, the DSP-4. The game already does what it did, so its ROM is enough.
