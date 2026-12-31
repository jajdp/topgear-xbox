# Changelog

## 1.1.1 — 2026-12-31

*Top Gear*, *Top Gear 2* and *Top Gear 3000* have been played with a controller, on a Series S. They go well, and the controller rumbles. The
README and `docs/HOW-IT-WORKS.md` say so now. The recipe, the patches and the package are the same as in 1.1.0.

## 1.1.0 — 2026-12-31

*Top Gear 3000*, which 1.0.0 had not tried on a console, runs on both: its whole first system, and a race with two players.

- **Its progress is kept.** The auto-save keeps the last password it gave, with your money and the parts of the car, and writes it in for you.
  1.0.0 said that its saved game was lost on closing it. That was wrong: its cartridge has no saved game, only passwords.
- Pausing it no longer shrinks the picture to 4:3.
- Built for the PC with Visual C++, its race is no longer a black screen. On the console that did not happen.
- The guide says how to start it, how to accelerate with **A**, how two people play it and how to go on another day.
- The patch of SDL3 is now `patches/09-sdl3-uwp.patch`. It has not changed.

## 1.0.0 — 2026-12-31

First release, on Top Gear PC 2.4.0.

- Three scripts that go from an empty folder to a signed package for an Xbox Series X or Series S in Developer Mode.
- *Top Gear*, *Top Gear 2* and *Top Gear 3000*, with your own ROMs, at 60 FPS at 1080p on both consoles.
- The launcher and the game in a single app, played with nothing but a controller.
- Spanish, in the launcher and in the options menu.
- Fast forward at 60 pictures per second.
- The sound comes back after going out to Home.
- *Top Gear*'s auto-save keeps the country you have just won, even if you close the game before racing there.
