# Building and installing it

*(Español: [INSTALL.es.md](INSTALL.es.md))*

From an empty folder to the game on the console. It was followed that way, with the commands on this page, before publishing it.
Steps 2, 3 and 6 take a couple of minutes, and download some 20 MB.

## 1. What the PC needs

| | |
|---|---|
| **Windows** | 10 or 11, 64-bit, and some 500 MB free on the drive you build on, besides what Visual Studio takes |
| **[Git](https://git-scm.com/downloads/win)** | Any recent version |
| **[Visual Studio 2022](https://visualstudio.microsoft.com/vs/older-downloads/)** | Community is enough, and free. In its installer: the **Desktop development with C++** workload, and under **Individual components**, these two, which its search box finds by name: **Universal Windows Platform tools** (`Microsoft.VisualStudio.ComponentGroup.UWP.Support`) and **C++ Clang Compiler for Windows** (`Microsoft.VisualStudio.Component.VC.Llvm.Clang`) |
| **Your own ROMs** | *Top Gear*, *Top Gear 2* and *Top Gear 3000* for the Super Nintendo, the American ones: those you have, because one is enough. The pictures, the tracks and the music come out of them. [These are the ones it takes](DEPENDENCIES.md#the-roms-it-takes) |

If something is missing, the scripts stop at once and say what.

**Every command on this page goes in the same place:**

> **Where to type this:** in **PowerShell** — press the **Windows** key, type `powershell` and press **Enter** — in a
> **normal** window, not “as administrator”. From the folder made for this, `C:\tg`.

## 2. Download everything

> **Where to type this:** in **PowerShell** — press the **Windows** key, type `powershell` and press **Enter** — in a
> **normal** window, not “as administrator”. These lines make the folder, `C:\tg`, and go into it.

```powershell
mkdir C:\tg
cd C:\tg
git clone https://github.com/jajdp/topgear-xbox
powershell -ExecutionPolicy Bypass -File topgear-xbox\tools\preparar.ps1
```

The folder can be another one, as long as its path is short and **has no spaces or accented letters**.

`preparar.ps1` fetches the game's code and SDL3 for the console, and puts our changes in them.

**It worked if** it ends with a green line, `todo listo en C:\tg` (“everything ready”). If it is cut halfway, run it again: what is
already there stays as it is.

## 3. Build the game

> **Where to type this:** in **PowerShell** — press the **Windows** key, type `powershell` and press **Enter** — in a
> **normal** window, not “as administrator”. From `C:\tg` (type `cd C:\tg` first).

```powershell
powershell -ExecutionPolicy Bypass -File topgear-xbox\tools\compilar.ps1
```

**It worked if** the last line starts with `listo: C:\tg\compilado`.

## 4. Your ROMs

Open the folder `C:\tg\roms`, which step 2 left empty, and copy your ROMs into it: one, two or all three. They have to end in `.sfc` or
`.smc`. The rest of the name makes no difference, because they are recognized by what they have inside.

You can also leave it empty and [copy them to the console later](#copying-the-roms-later).

## 5. The certificate

A console only installs signed packages, and the signature is yours. **Once and never again**, create a certificate:

> **Where to type this:** in **PowerShell** — press the **Windows** key, type `powershell` and press **Enter** — in a
> **normal** window, not “as administrator”. From any folder.

```powershell
New-SelfSignedCertificate -Type Custom -Subject 'CN=My Xbox packages' -FriendlyName 'My Xbox packages' `
    -KeyUsage DigitalSignature -CertStoreLocation 'Cert:\CurrentUser\My' -NotAfter (Get-Date).AddYears(5) `
    -TextExtension @('2.5.29.37={text}1.3.6.1.5.5.7.3.3', '2.5.29.19={text}')
```

It stays in your Windows user, and the console does not need a copy.

## 6. The package

> **Where to type this:** in **PowerShell** — press the **Windows** key, type `powershell` and press **Enter** — in a
> **normal** window, not “as administrator”. From `C:\tg` (type `cd C:\tg` first).

```powershell
powershell -ExecutionPolicy Bypass -File topgear-xbox\tools\empaquetar.ps1 -Version 1.0.0.0
```

**It worked if** it says which games go inside, `con Top Gear, Top Gear 2` (“with…”), and ends with
`listo: C:\tg\paquetes\TopGearXbox_1.0.0.0_x64.msix`. Next to it, it leaves `Microsoft.VCLibs.x64.14.00.appx`, Microsoft's C++
libraries, which the console asks for. If you already had certificates of your own it stops and lists them: pick one with
`-Certificado 'CN=My Xbox packages'`.

⚠ That package has your ROMs inside: it is for your consoles, not for sharing.

The package comes out with plain images: the letters TG on a dark blue background. To use your own, see [ASSETS.md](ASSETS.md).

## 7. Install it

The console has to be in **Developer Mode** ([how to turn it on](https://learn.microsoft.com/windows/uwp/xbox-apps/devkit-activation)),
**with a profile signed in**, and with its portal enabled: in **Dev Home**, on the **Home** tab, **Remote Access Settings**,
tick **Enable Xbox Device Portal** and set a user name and a password. Dev Home shows the address there.

1. On the PC, open that address in a browser: `https://`, the console's numbers and `:11443` at the end. The browser warns that
   the site is not trusted, because the certificate is the console's own: go on anyway, and type that user name and password.
2. On **Home**, under **My games & apps**, press **Add**.
3. Choose `C:\tg\paquetes\TopGearXbox_1.0.0.0_x64.msix` and press **Next**.
4. As a dependency, choose `C:\tg\paquetes\Microsoft.VCLibs.x64.14.00.appx`, and press **Start**.

**It worked if** **Top Gear** shows up in that list. If the console says there is no room, see
[that section](#if-the-console-says-there-is-no-room).

## 8. Play

It opens on the launcher, with a page for each game: **LB** and **RB** go from one to another, **Menu** starts the one you are on, and **Y**
changes the language between English, Portuguese and Spanish.

| What | Xbox controller |
|---|---|
| Steer | The D-pad or the left stick |
| Accelerate | **Y** |
| Brake | **X** |
| Nitro | **B** |
| Gear down and up. *Top Gear 3000* has no gears: there they change weapon | **LB** and **RB** |
| Pause, and accept in the menus of *Top Gear* and *Top Gear 2* | **Menu** |
| Accept in the menus of *Top Gear 3000* | **A** |
| The options, while you play | **View** |
| Fast forward, for menus and waits | Hold the right stick to the right |
| Frame counter | Click the right stick. It starts turned on, at the top |
| The Super Nintendo's SELECT | Click the left stick |

- **To start *Top Gear 3000*:** on its title, **CHAMPIONSHIP**, **1 PLAYER FULL** and **RACE**. After the track comes the shop, with the parts of the
  car: **EXIT**, at the bottom, takes you to the race. Its opening lasts almost a minute and cannot be skipped: fast forward gets you through it.
- **To accelerate with A** in *Top Gear*: **OPTIONS**, **1 PLAYER**, and after the name and the gears, in **CONTROL METHOD**, pick **TYPE D**. In
  *Top Gear 3000*, before racing: in **CONTROL**, go up to **Accelerate**, press **A**, and leave with **EXIT**.
  The games come as they were: each button is where it was on the Super Nintendo's controller, and there one accelerated with the top one.
- **Two players:** in *Top Gear*, in **OPTIONS**, left and right change **1 PLAYER** for **2 PLAYERS**. In *Top Gear 2* it is the same with
  **1P GAME**, on the title. In *Top Gear 3000*, **CHAMPIONSHIP** and **2 PLAYERS**. Player 1 is whoever pressed on the launcher, and player 2,
  the next one to press a button.
- **A single player's *Top Gear* has the screen split in two**, with your rival below, as on the cartridge. To have all of it for you:
  **1P full view** on the launcher, or **Full-screen view** in the options that **View** opens.
- **Your progress is kept by itself.** In *Top Gear*, the countries you have got to show their flag and ask for no password. In *Top Gear 2*,
  **CONTINUE GAME** already has the last password in it: **A** accepts it. In *Top Gear 3000*, so does **PASSWORD**, in **CHAMPIONSHIP**: accept it
  with **A** and go on with **RACE**, with your money and your parts.
- **Going out with the Xbox button:** the game stops, and it goes on from there when you come back. If the console closes it meanwhile, it
  starts at the launcher, with your progress, your times and your settings, and without the race you were running.
- **B does not close the launcher.** The way out is the Xbox button.

## 9. Update it, or remove it

**A new package**, with another ROM, with new images or because this recipe has changed: `git -C topgear-xbox pull`, then steps 2 (only its
last line), 3 and 6 again, with the version one higher each time — the console refuses a different package with the same number, and a
lower one. Close the game and install it on top, as in step 7: the progress and the settings stay.

**Remove it from the console**: in Dev Home, on the game, the **View** button and **Uninstall**. ⚠ It takes **your progress** with it: it is
in `LocalState`, and the portal's **File explorer** lets you download it first, one file at a time.

**From the PC**: delete `C:\tg`. And the certificate, if you do not want it for anything else: in `certmgr.msc`, under **Personal**, and the
copy Windows leaves under **Intermediate Certification Authorities**.

## Copying the ROMs later

If the package went without a ROM, or you find another one afterwards, there is no need to make it again:

1. **Open the game once** on the console: until then, the folder they go in does not exist.
2. In the portal: **File explorer** → **LocalAppData** → the folder that starts with `TopGearXbox` → `LocalState`. Upload them there.
3. On the launcher, on that game's page, press **X** (**Search again**).

## If the console says there is no room

A program's first installation goes through a part of the console of only 5 GB, which everything you install shares. When it is almost
full it answers `There is not enough space on the disk` (`0x80070070`), however much is free elsewhere. Updates go somewhere else. So a
minimal package goes in first, the **seed**, and then the real one, which by then is an update:

> **Where to type this:** in **PowerShell** — press the **Windows** key, type `powershell` and press **Enter** — in a
> **normal** window, not “as administrator”. From `C:\tg` (type `cd C:\tg` first).

```powershell
powershell -ExecutionPolicy Bypass -File topgear-xbox\tools\empaquetar.ps1 -Version 0.9.0.0 -Semilla
```

Install `C:\tg\paquetes\TopGearXbox_0.9.0.0_x64-semilla.msix` as in step 7, do not open it, and do step 7 again with the real package.

## When it goes wrong

| What you see | What it is |
|---|---|
| `A Visual Studio 2022 le falta: …` | That component is not installed: add it with the Visual Studio Installer |
| `La carpeta … lleva espacios, eñes o acentos` | The path has spaces or accented letters: use another folder, such as `C:\tg` |
| A step that starts with `preparar-` fails | There is no connection, or it was cut. Run it again |
| `… no es ninguna de las tres que admite el juego` | That ROM is not the American one, or it has been changed: [these are the ones it takes](DEPENDENCIES.md#the-roms-it-takes) |
| On the console, `This game's ROM isn't there yet` | The package did not have that ROM: [copy it](#copying-the-roms-later), or put it in `C:\tg\roms` and do steps 6 and 7 again with a higher version |
| The console rejects the package, or installs it and it is still the old one | The version did not go up: step 6 with a higher `-Version` |
| The game is installed, and opening it does nothing | Nobody is signed in on the console: it happens after every restart |
| In a race, **A** does nothing | It is **Y** that accelerates: [step 8](#8-play) says how to change it |
| In the menus of *Top Gear 3000*, **Menu** does nothing | There it is **A** that accepts |

What the game says about itself is in `LocalState\arranque.txt`, and what it said the time before, in `arranque-anterior.txt`.
