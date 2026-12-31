# How it works

*(Español: [HOW-IT-WORKS.es.md](HOW-IT-WORKS.es.md))*

## The way, script by script

| Script | What it does |
|---|---|
| `preparar.ps1` | Fetches the game's code and SDL3 for the console, each at its commit, and puts the patches of `patches/` in them |
| `compilar.ps1` | Builds SDL3, and then the game for the console: the author's own files, plus the ones in `src/` |
| `empaquetar.ps1` | Puts the program, SDL3, your ROMs and the first settings together, with your certificate's name and the version in the manifest; draws the images that are missing (`imagenes.ps1`), and packages and signs |

What they share is in `comun.ps1`: where each thing goes, how Visual Studio is found, and how each step leaves its log.

## The pieces

[Top Gear PC](https://github.com/thebradshaw/topgear-pc) is the three games' programs rewritten in C from their cartridges. The pictures, the
tracks and the music are not in it: it reads them from your ROMs every time it opens. What the Super Nintendo's picture and sound chips did is
done by [LakeSnes](https://github.com/angelo-wf/LakeSnes), a small emulator that goes inside. The window, the controllers and the speaker
are SDL3's.

On a PC there are two programs: a launcher, where one picks the game and its options, and the game. On the console there can only be one, with
a single window. `src/main.cpp` directs it, and `src/uwp.h`, which goes in front of the two when they are built, changes seven of SDL's functions
for ours. That way their code is not touched for this.

| The game expects | On the console | What is done |
|---|---|---|
| The launcher to open another program and close | An app cannot open programs | The launcher notes down the game and ends. The game is loaded as a library (`topgear.dll`), and unloaded on the way out, which leaves all its variables at zero again. Then the launcher comes back |
| To make and destroy its window every time | It is always the same one | It is given the one there is, as if it were new, and told again about the controllers |
| To write next to the program | That folder is read-only | It works in `LocalState`. The first settings are copied there if they are missing |
| The ROMs next to the program | They go inside the package | They are looked for in `LocalState` and in the package |
| The B button to be just another button | It can take you out of the app | SDL3 is told to keep it (`SDL_HINT_WINRT_HANDLE_BACK_BUTTON`) |
| What it writes to be seen | There is nowhere to | It goes to files: [What it leaves on the console](#what-it-leaves-on-the-console) |

The compiler of the game and of the emulator is clang, the one that comes with Visual Studio. It draws the very same pictures as Visual C++,
and each one takes 27 % less work, which is what fast forward needs.

## What changes, patch by patch

Each patch goes on top of the one before.

| Patch | What it does | Good for |
|---|---|---|
| `01-fibers.patch` | The “fibers”, the threads the game takes turns with, are made with the functions a Store app may use. And the author's comparison between the C code and the cartridge stops looking at a filler byte, which changes with the compiler | Everyone |
| `02-spanish.patch` | Spanish, in the launcher and in the game's options menu, which was only in English. The texts are in `src/lang_es.h` | Everyone |
| `03-fast-forward.patch` | [Fast forward](#fast-forward) without drawing what is not shown | Everyone |
| `04-console.patch` | Playing with nothing but a controller, menus for a television, and the frame counter | The console; the counter, the PC too |
| `05-auto-save.patch` | *Top Gear*'s auto-save takes a country as reached when the game shows its password. It used to wait until a race had been run there: whoever won the country before and turned the console off right then lost it | Everyone |
| `06-sdl3-uwp.patch` | In SDL3: [the sound on coming back](#the-sound-on-coming-back-from-home), three waits that had no end and now have one, and the simulated controller, which the tests use | Any game with SDL3 on the console |

## Fast forward

It ran four whole frames for each one it showed, drew them all, and made up any delay at once. One frame takes 8 ms on the console. Four do not
fit in the 16.7 there are, the delays piled up, and the picture fell to **7.9 per second**.

Two thirds of that time go on drawing. Now the frames nobody sees run without being drawn, and a delay is not made up. The result: 59.94 per
second, at four times the speed, on both consoles.

Nothing else changes, and that was checked with four recorded games, one of them with two players: the memory and the last picture are identical,
and so are the 5,625 pictures that are shown. It can be repeated with the author's own tool: `tg_headless --draw-every 4`.

## The sound on coming back from Home

When you go out with the Xbox button, the console stops the game and cancels its sound. On the way back it answers
`AUDCLNT_E_RESOURCES_INVALIDATED` (`0x88890026`). SDL3 does not know that notice and takes the speaker for dead: the game went on, in silence. The
patch does two things:

- It treats the notice as a device that was lost, and opens it again.
- If the sound has gone a while without asking for data, it asks it. A canceled one does not speak again, and SDL3 waited for it forever.

**It is SDL3's, and not this game's**: it can happen to any other on the console.

## The controllers

- The console can list a controller that nobody is holding. So player 1 is not the first one on the list, but **whoever presses** on the launcher; and
  player 2, the next one to press.
- The Xbox button never reaches the game. The options menu, which opens with it on a PC, is on **View**, and the Super Nintendo's SELECT goes to the
  left stick.
- The other buttons go by their place: the bottom one is the bottom one. They can be changed in the options, in **Gamepad controls...**.

## How it goes

Measured on 2026-12-31, at 1920×1080:

| | Xbox Series X | Xbox Series S |
|---|---|---|
| Pictures per second, in a race | 59.94 | 59.94 |
| The one that takes longest | 17 ms; 23 on going into a race of two | 17 ms |
| Work per picture, out of the 16.7 ms there are | From 7.3 to 8.9 ms | From 8.0 to 9.0 ms |
| With fast forward, at four times the speed | 59.94; 11.4 ms of work, 17 the worst | 59.94; 12.0 ms, 18 the worst |
| On opening | One picture of 0.08 to 0.16 s | Two stops, of 0.3 to 0.5 s |

The two stops of the Series S are the console's: the game has the picture ready, and waits for the screen to take it. They do not come back.

## What it leaves on the console

In `LocalState`, which the portal's **File explorer** shows:

| | |
|---|---|
| `settings.txt`, `launcher.txt` and `controls.txt` | The options, the launcher's language and game, and the buttons, if you change them |
| `progress.txt` and `password2.txt` | How far you have got in *Top Gear*, and the last password of *Top Gear 2* |
| `best-times.txt` and `ghosts*.bin` | Your best times, and the races your ghost repeats |
| `arranque.txt` and `arranque-anterior.txt` | The start, step by step, the controllers, and the crashes, with their place in the code. The last one, and the one before |
| `ritmo.txt` and `ritmo-anterior.txt` | Every 10 seconds, how many pictures per second it was doing and how long the longest took |
| `salida.txt` and `errores.txt` | What the game and SDL3 write |

The places that show up in `arranque.txt` (`topgear.dll+0x…`) are looked up in `compilado\topgear-dll.map` and `topgear-exe.map`.

## Switches for tests

Two text files in `LocalState`. Without them, everything is as it should be:

- `pruebas.txt` presses a simulated controller, one press per line: the second, the controller (`m1` or `m2`), the button or the stick with its
  direction, and how many milliseconds. For instance, `5 m1 a` or `20 m1 rightx+ 4000`.
- `argumentos.txt`, with one of the game's options on each line.

## How this was verified

**The recipe.** The guide was followed from an empty folder, with the PowerShell that comes with Windows, and the package that came out was
installed on a Series S: the launcher opened there, and the start of a race ran at 59.94. The program is the same one that was tested before on
both consoles: linked in the same order, the 5,555 entries of the linker's maps have the same name and are in the same place.

**The game against the cartridge**, on a PC, with the author's tests and our changes in: the 18 of *Top Gear*, the 25 of *Top Gear 2* and the three
long sessions. All of them pass. They compare the memory and the picture with the cartridge's.

**On the consoles**, driving them from a computer and with photos of the screen:

| Test | Consoles |
|---|---|
| The launcher: language, options, and going from one game to another | Both |
| A race of *Top Gear 2* in widescreen | Both |
| *Top Gear*: its menus and the start of a race, with the screen split and with all of it | Both |
| *Top Gear*: winning the first country, with its four races to the finish, and racing in the second | Series S |
| Winning it and closing without racing in the second: on coming back it is open, with its flag | Series S |
| The ghost car of both, and the best times of *Top Gear*, on opening it again | Series S |
| *Top Gear 2*: the password of a country that was won, which on coming back is already written in **CONTINUE GAME** | Series S |
| Two players, each controller with its car | *Top Gear*, Series S; *Top Gear 2*, Series X |
| The options menu and the frame counter | Both |
| Fast forward | Both |
| Going back to the launcher and opening the other game | Both |
| Going out with the Xbox button and coming back, on a menu and in the middle of a race: it goes on from there, with sound | Series X |
| Closing it and opening it: the options that were changed stay | Series S |
| A newer package on top: it updates, and keeps the settings | Both |
| A package with no ROM: one is copied with the portal, without closing the game, and **X** finds it | Series S |

The winner of the first country is a program: it raced before on a PC, with the same code, and the console repeated every press. The
password of *Top Gear 2* was seen with one of its author's tests, which gets to the end of a country without running its four races. The game saves
nothing while it repeats a recorded game, so the saves were seen with a test build that does.

**The sound** was recorded in three races on the Series X: not one cut.

**Not tried on the console:** a real controller, the rumble and *Top Gear 3000*. ⚠ In *Top Gear 3000*, the saved game is lost on closing it: the
author's program does not write it to a file yet.
