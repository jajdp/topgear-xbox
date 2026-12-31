# Notice

*(Español: [NOTICE.es.md](NOTICE.es.md))*

## Not affiliated

Unofficial, noncommercial fan project. **Not affiliated with, endorsed by or connected to** Kemco, Gremlin, Nintendo, Microsoft, or the authors
of the projects it builds on. *Top Gear*, *Super Nintendo*, *Xbox* and all related names and marks belong to their respective owners. Nothing
here is for sale.

## What this repository does not distribute

No ROM, and nothing taken out of one. No game. No built binary or package. None of the libraries that go in the package. No saved progress. No
package images: the ones used on the consoles show artwork that is not ours. No signing certificate, and no thumbprint of one. The
`.gitignore` blocks all of it by extension.

The scripts download the other projects from where their authors publish them, on your PC, when you run them. The ROMs are yours, and never
travel through here.

## What it does contain of other people's work

| | Lines | What it is | License |
|---|---|---|---|
| `patches/01-fibers.patch` to `08-top-gear-3000-pause.patch` | 261 taken away, and 920 around ours, in 32 files | Of [Top Gear PC](https://github.com/thebradshaw/topgear-pc), and in two of those files, of [LakeSnes](https://github.com/angelo-wf/LakeSnes). The patches need them to find their place. Of the 1,410 they add, some are those same ones with a change; and in the last two, a few routines of *Top Gear 3000*, those of its password and of its pause, are written in C from what its cartridge does, as the rest of that program is | GPL-3.0; LakeSnes, MIT |
| `patches/09-sdl3-uwp.patch` | 7 taken away, and 72 around ours, in 3 files | Of [SDL3](https://github.com/libsdl-org/SDL) and of [SDL3-uwp](https://github.com/XboxEmulationHub/SDL3-uwp). The 49 it adds are ours, and can be used under the same license | zlib |
| `patches/LICENSE-LakeSnes.txt`, `patches/LICENSE-SDL3.txt` and `LICENSE` | 21, 18 and 674 | The licenses of LakeSnes and of SDL3, and the GNU GPL-3.0, which is Top Gear PC's and this repository's | — |

The rest is ours: `src/`, the scripts, the manifest and the documentation.

## The package you build is yours, and only yours

It has your ROMs inside, and the logos of the three games, which the launcher shows and which are not under the GPL: all of that belongs to
their owners. Do not hand it over to anyone.

## Takedown

Write to **jajdpmail@gmail.com** and it comes down. No argument, no delay.
