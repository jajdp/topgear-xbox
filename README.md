# Top Gear on Xbox — a UWP port

How to take [Top Gear PC](https://github.com/thebradshaw/topgear-pc) 2.4.0, which has *Top Gear* (1992), *Top Gear 2* (1993) and *Top Gear
3000* (1995), of the Super Nintendo, rewritten in C, and run it **on an Xbox Series X or Series S in Developer Mode**.

*(Español: [README.es.md](README.es.md))*

What the games do is C code built for the console, and the pictures, the tracks and the music come out of your own ROMs. The Super
Nintendo's picture and sound chips are the ones of a small emulator that goes inside. It runs at 60 FPS at 1080p on both, in widescreen,
with one or two players. *Top Gear 3000* shows 60 too, but its races move 30 times a second: its program goes no further.

**To build it and install it: [docs/INSTALL.md](docs/INSTALL.md)**, from an empty folder to the game on the console.

## Which console this was tested on

**An Xbox Series X and an Xbox Series S**, both in Developer Mode, driving them from a computer: the launcher, races of the three games
with one and with two players, the whole first country of *Top Gear*, the whole first system of *Top Gear 3000*, what gets saved, the options,
fast forward, and going out to Home and coming back. **The three have been played with a controller too, on the Series S: they go well, and the
controller rumbles.** What was tested and what was not is in [how this was verified](docs/HOW-IT-WORKS.md#how-this-was-verified).

If you play it, [say how it went here](https://github.com/jajdp/topgear-xbox/issues).

## What is here

| | |
|---|---|
| `tools/` | Three scripts that go from an empty folder to a signed package: they download, build and package, with everything in the exact version this was tested with. And the two they lean on |
| `patches/` | What changes in the game, in eight patches that go one on top of the other, and in SDL3, in another one. [Seven of them are good for the PC too](docs/HOW-IT-WORKS.md#what-changes-patch-by-patch) |
| `src/` | The way in for the console: what has the launcher and the game take turns in a single app |
| `package/` | The manifest, and the settings it comes with. There is nothing to edit in it |
| `docs/` | [The step-by-step](docs/INSTALL.md), [how it works](docs/HOW-IT-WORKS.md), [the exact versions](docs/DEPENDENCIES.md) and [the package's images](docs/ASSETS.md), in English and Spanish |

## What is **not** here

No ROM, nothing taken out of one, no built program, no package, no artwork, no signing certificate, and none of the libraries that go in the
package: the scripts bring them from where their authors publish them. See [`NOTICE.md`](NOTICE.md).

## What you need first

| | |
|---|---|
| A PC | With Windows 10 or 11, Git and Visual Studio 2022. [INSTALL.md](docs/INSTALL.md) says which parts of it |
| Your own ROMs | The American ones of the games you want to play. One is enough |
| An Xbox | Series X or Series S, in Developer Mode |

## What it had to solve

These are the things that cost time. The recipe already deals with all of them:

| | Symptom | Fix |
|---|---|---|
| 1 | On a PC, the launcher opens another program and closes. The console only opens UWP apps, and one cannot open another program | Both go in a single app and take turns. The game is a library that is loaded to play and unloaded on the way out, so it always starts from zero |
| 2 | Fast forward drops to 8 pictures per second | It drew four pictures for each one it showed. The ones nobody sees are no longer drawn, and it stays at 60. **It is good for the PC too** |
| 3 | On coming back from Home, the game goes on without sound | The console gives a notice that SDL3 does not know (`0x88890026`), and SDL3 takes the speaker for dead. Now it opens it again. **It can happen to any game with SDL3** |
| 4 | No controller works | SDL3 has the console's reader turned off, and has to be told (`SDL_HINT_JOYSTICK_WGI`) |
| 5 | Player 1 is a controller nobody is holding | The console can list them. Here player 1 is whoever presses, and player 2, the next one |
| 6 | The options menu does not open, and cannot be read from the sofa | It opened with the Xbox button, which the console keeps for itself. Now it is **View**, with larger letters |
| 7 | It installs, and does not open: `0x8027025B` | The C++ libraries go as a dependency, and not inside the package |
| 8 | The package does not fit, though there is room | A first installation goes through a small part of the console. A minimal package goes in first, and the real one as an update |
| 9 | You win a country in *Top Gear*, turn the console off, and on coming back it is not open | The game did not take it as reached until a race had been run there. Now it is saved as soon as its password is shown. **It is good for the PC too** |
| 10 | *Top Gear 3000* does not remember how far you got | Its cartridge had no memory: it gave a password on reaching each system. Now the last one is kept, and comes already written. **It is good for the PC too** |
| 11 | Pausing *Top Gear 3000* shrinks the picture to 4:3 | Only races are drawn wide, and the pause did not say it was in one. Now it does. **It is good for the PC too** |
| 12 | The race of *Top Gear 3000* is a black screen, if it is built for the PC with Visual C++ | Its cartridge has one more chip, which is read byte by byte. Two reads went in one expression, and each compiler picks which goes first. Now each has its own line. The console never had this: here it is built with clang |

[HOW-IT-WORKS.md](docs/HOW-IT-WORKS.md) has the detail.

## Credits and license

**Almost none of what makes this work is ours.** This repository is a recipe that glues together other people's work; without any one
of these pieces there would be no port at all.

| What it does | Who made it | License |
|---|---|---|
| **[Top Gear PC](https://github.com/thebradshaw/topgear-pc)** — the three games rewritten in C, the launcher, the widescreen, the smooth motion, the ghosts: what is built here | **thebradshaw** (Vibe Slop Studios) | GPL-3.0 |
| **[LakeSnes](https://github.com/angelo-wf/LakeSnes)** — inside it, the Super Nintendo's picture and sound, and what its C code is checked against | **angelo_wf** and contributors | MIT |
| **[SDL3](https://github.com/libsdl-org/SDL)** — the window, the picture, the sound and the controllers | **Sam Lantinga** and contributors | zlib |
| **[SDL3-uwp](https://github.com/XboxEmulationHub/SDL3-uwp)** — SDL3 on the Xbox | **SternXD** and **worleydl**, of Xbox Emulation Hub | zlib |

**The way in for the console, the changes, the Spanish, the scripts and this documentation** are by **Recompilaciones**, under the same
license as the game, the [GNU GPL-3.0](LICENSE). What `patches/09-sdl3-uwp.patch` adds to SDL3 can also be used under SDL3's own.

None of these people made this version for the Xbox. If something fails on the console,
[say so here](https://github.com/jajdp/topgear-xbox/issues), and not to them.

*Top Gear*, *Top Gear 2* and *Top Gear 3000* belong to their owners: Kemco and Gremlin made them, for Nintendo's console. This project is not
affiliated with them, with Microsoft or with the authors of the projects above, and it distributes nothing that belongs to them: see
[`NOTICE.md`](NOTICE.md). Rights holders can write to **jajdpmail@gmail.com**.
