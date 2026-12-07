<p align="center">
  <img src="docs/screenshots/escaper-droid-title.png" width="600" alt="Escaper Droid in ASCII">
</p>

<h1 align="center">openWRTgames</h1>

<p align="center">
  <b>Ten Arduboy games by TEAM a.r.g., playable on your OpenWrt router – in the terminal, over SSH, in colour ASCII.</b><br><br>
  <a href="https://t-arg.github.io/openWRTgames/"><b>Website</b></a> ·
  <a href="#install-in-one-line">Install</a> ·
  <a href="#the-games">The games</a> ·
  <a href="https://paypal.me/TEAMargJO3RI">PayPal</a> ·
  <a href="https://buymeacoffee.com/TEAMarg">Buy me a coffee</a>
</p>

---

These are the real Arduboy games – the same game code that runs on the little handheld – with a new screen and
keyboard layer for the terminal. No emulator, no libraries, no packages to install: every game is one small file
(about 50 KB) that runs straight on the router.

## Install in one line

1. Log in to your router: `ssh root@192.168.1.1` (use your router's address)
2. Paste this and press Enter:

```sh
wget -qO- https://raw.githubusercontent.com/T-arg/openWRTgames/main/install.sh | sh
```

3. Type **`games`** and pick a game.

That's it. Make your terminal window big enough first: **at least 128 × 32 characters** (on a Mac, a full-screen
Terminal window or a slightly smaller font with ⌘ − does it). The game tells you if the window is too small.

<details>
<summary>More install options</summary>

Install only some games (use the names from the table below):

```sh
wget -qO- https://raw.githubusercontent.com/T-arg/openWRTgames/main/install.sh | sh -s sirene yumyum
```

Remove all games again (your saved games stay):

```sh
wget -qO- https://raw.githubusercontent.com/T-arg/openWRTgames/main/install.sh | sh -s remove
```

No internet on the router? Download the repository on your computer and copy a game across yourself:

```sh
scp -O Sirene/bin/sirene-armv7 root@192.168.1.1:/usr/bin/sirene
ssh -t root@192.168.1.1 'chmod +x /usr/bin/sirene && sirene'
```

The installer puts the games in `/usr/bin`. After a firmware upgrade (sysupgrade) just run the one-liner again.
</details>

### Which routers?

| Processor (`uname -m`) | Works | Examples |
|---|---|---|
| `armv7l` | ✅ | ipq40xx, ipq806x, mvebu, many 32-bit ARM routers |
| `x86_64` | ✅ | OpenWrt on a PC, a mini PC or a virtual machine |
| `aarch64`, `mips`, … | not yet | [open an issue](https://github.com/T-arg/openWRTgames/issues) and tell us your router |

The games use no C library and no OpenWrt packages, so the OpenWrt version doesn't matter.

## Playing

The game starts with a screen that shows the keys. Press **Enter** to start.

| Arduboy | Keyboard |
|---|---|
| ↑ ↓ ← → | arrow keys |
| A button | a  x  s  e |
| B button | b  c  d  r |
| view | v  —  ASCII / B-W / COLOR |
| quit | q  or  Esc |

Every game looks three ways – press **v** to switch, the game remembers your choice:

- **ASCII** – colour ASCII art: edges become `/ \ | - _`, solid parts get their own characters and every
  character, enemy and object has its own colour.
- **B-W** – the exact black-and-white Arduboy screen, two pixels per character (`▀ ▄ █`).
- **COLOR** – the same blocks as B-W, in the colours of the ASCII view.

ASCII and COLOR need a terminal with 24-bit colour: macOS Terminal, iTerm2, Ghostty, kitty, WezTerm, Windows
Terminal and almost every Linux terminal. Windows users: open Windows Terminal and type the same `ssh` command.

## The games

| | |
|---|---|
| <img src="docs/screenshots/escaper-droid-play.png" width="260"> | **[Escaper Droid](EscaperDroid/)**<br>An isometric puzzle game: guide the little droid out of every room. Push boxes, dodge spikes and enemies, find the exit.<br>`escaper-droid` · [original game](https://t-arg.github.io/ID-20-Escaper-Droid/) |
| <img src="docs/screenshots/chickencross-play.png" width="260"> | **[Why Did the Chicken Cross the Road](ChickenCross/)**<br>Hop the chicken across roads, rivers and runways. The world keeps scrolling, so don't stand still for too long.<br>`chickencross` · [original game](https://t-arg.github.io/ID-39-Why-Did-The-Chicken-Cross-The-Road/) |
| <img src="docs/screenshots/yumyum-play.png" width="260"> | **[YUM YUM](YumYum/)**<br>A maze chase up an endless isometric maze: eat the dots, run from the ghosts, grab big balls, springs and bombs.<br>`yumyum` · [original game](https://t-arg.github.io/ID-22-YUM-YUM/) |
| <img src="docs/screenshots/blobattack-play.png" width="260"> | **[Blob Attack](BlobAttack/)**<br>Falling pairs of blobs: make groups of four of a kind to pop them before the pit fills up. Art by CastPixel.<br>`blobattack` · [original game](https://t-arg.github.io/ID-28-Blob-Attack/) |
| <img src="docs/screenshots/begemmed-play.png" width="260"> | **[BEGEMMED](Begemmed/)**<br>Swap gems to line up three or more of a kind, while the steam machine keeps the time.<br>`begemmed` · [original game](https://t-arg.github.io/ID-30-BEGEMMED/) |
| <img src="docs/screenshots/mysticballoon-play.png" width="260"> | **[Mystic Balloon](MysticBalloon/)**<br>A platformer: jump, float with your balloon and suck up the enemies to find the key and the exit.<br>`mysticballoon` · [original game](https://t-arg.github.io/ID-34-Mystic-Balloon/) |
| <img src="docs/screenshots/trollyfish-play.png" width="260"> | **[Trolly Fish](TrollyFish/)**<br>Swim through the sea, dodge the bad fish, jellyfish and eels, catch the starfish and the power-ups.<br>`trollyfish` · [original game](https://t-arg.github.io/ID-36-Trolly-Fish/) |
| <img src="docs/screenshots/viruslqp79-play.png" width="260"> | **[VIRUS LQP-79](VirusLQP79/)**<br>Amy fights her way through a city full of zombies: rescue the survivors and reach the exit.<br>`viruslqp79` · [original game](https://t-arg.github.io/ID-40-VIRUS-LQP-79/) |
| <img src="docs/screenshots/sirene-play.png" width="260"> | **[Sirene](Sirene/)**<br>A shooter under the sea: the mermaid fights fish, octopuses, sharks and pirates with her trident and magic.<br>`sirene` · [original game](https://t-arg.github.io/ID-42-Sirene/) |
| <img src="docs/screenshots/arduventure-play.png" width="260"> | **[Arduventure](Arduventure/)**<br>Trail of the Blade: a real role-playing adventure. Explore the world, talk to people, fight monsters, find the blade.<br>`arduventure` · [original game](https://t-arg.github.io/ID-46-Arduventure/) |

Every game folder has its own README with the keys, the changes from the Arduboy version, and how to build it.

## What's different from the Arduboy versions?

- **No sound.** A router has no speaker, so the sound and jukebox options are gone from the menus.
- **OPENWRT instead of ARDUBOY** in the intros.
- The colours and the ASCII look are new; the gameplay is the original.

## Building

Every game builds with clang and lld on any computer, for armv7 and x86_64:

```sh
cd Sirene && sh build.sh
```

To play a game on a Mac or Linux desktop:

```sh
cd Sirene && clang++ -std=c++17 -O2 -w -Isrc/platform src/platform/term_mac.cpp -o sirene-mac && ./sirene-mac
```

`src/game/` is the Arduboy game; `src/platform/` is the terminal layer (the same for every game): screen, keyboard,
timing and save file, talking to the Linux kernel directly.

## Support

Made with ❤ by **TEAM a.r.g.** – find all our Arduboy games on [t-arg.github.io](https://t-arg.github.io/).
If you enjoy these, you can say thanks with a coffee:

<a href="https://paypal.me/TEAMargJO3RI"><img src="https://img.shields.io/badge/PayPal-donate-0070ba?style=for-the-badge&logo=paypal&logoColor=white" alt="PayPal"></a>
<a href="https://buymeacoffee.com/TEAMarg"><img src="https://img.shields.io/badge/Buy%20me%20a%20coffee-FFDD00?style=for-the-badge&logo=buymeacoffee&logoColor=black" alt="Buy me a coffee"></a>

## License

MIT – see [LICENSE](LICENSE) and the LICENSE file in each game folder.
