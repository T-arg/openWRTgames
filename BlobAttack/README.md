# Blob Attack – for OpenWrt

Drop the falling pairs of blobs and make groups of four of a kind to pop them, before the pit fills up. Art by CastPixel.

Made for the [Arduboy](https://arduboy.com) by TEAM a.r.g. (JO3RI). This is the same game code, running in a terminal,
over SSH, on your OpenWrt router. It needs a terminal window of **at least 128 × 32 characters**.

## Install on the router

Copy the binary for your router from `bin/` (OpenWrt has no SFTP server, so `scp` needs `-O`):

```sh
scp -O bin/blobattack-armv7 root@192.168.1.1:/root/blobattack
ssh -t root@192.168.1.1 'chmod +x /root/blobattack && /root/blobattack'
```

| Binary | Routers |
|---|---|
| `bin/blobattack-armv7` | 32-bit ARM, ARMv7 Cortex-A7 and up (e.g. ipq40xx). Check with `uname -m` → `armv7l` |
| `bin/blobattack-x86_64` | OpenWrt on x86-64 (and any 64-bit PC Linux) |

The binaries are static and use no C library, so they do not depend on the OpenWrt version (about 50 KB each).

## Start screen and keys

The game starts with a screen that shows the keys and whether the window is big enough. Press **Enter** to start.

| Key | Arduboy button |
|---|---|
| ↑ ↓ ← → arrow keys | UP DOWN LEFT RIGHT |
| a, x, s, e | A button |
| b, c, d, r | B button |
| q, Esc | quit |
| v | view: ASCII / B-W / COLOR |

In the game:

| Button | Does |
|---|---|
| Arrow keys | ← → move, ↓ drop faster, ↑ pause / continue; on the title ← → choose PLAY / INFO |
| A button | select / turn left |
| B button | select / turn right |

Every tap counts, however fast you tap. Most terminals only report "key went down" plus auto-repeat, so the game
learns your computer's key-repeat timing the first time you hold a key. Terminals with the kitty keyboard protocol
(Ghostty, kitty, WezTerm, iTerm2) send real key-up events; the game detects this automatically.

## Three views

Press **v** to switch; the choice is remembered.

- **ASCII** – coloured ASCII art: lines become `/ \ | - _ . '`, solid parts are filled with characters that suit them,
  every picture of the game has its own colour.
- **B-W** – the exact black-and-white Arduboy screen, two pixels per character (`▀ ▄ █`).
- **COLOR** – the same full blocks as B-W, in the colours of the ASCII view.

ASCII and COLOR use 24-bit colour (Terminal on macOS 26, iTerm2, Ghostty, kitty, WezTerm and most Linux terminals).
If the colours look wrong in your terminal, use B-W.

## Changes from the Arduboy version

- No sound: the music, the sound effects, the CONF (sound) item and the jukebox (JBOX) are gone; the menu is PLAY / INFO.
- The intro spells OPENWRT instead of ARDUBOY.
- `drawRle` tags the pixels it writes for the colour views; the picture `pause` is called `pauseWord` (macOS already has a `pause`).

## Notes

- Saved in `$HOME/.blobattack.sav` (`/root/.blobattack.sav` on the router, kept after a reboot).
- 60 frames per second; only the characters that change are sent.

## Play it on a Mac (for testing)

```sh
clang++ -std=c++17 -O2 -w -Isrc/platform src/platform/term_mac.cpp -o blobattack-mac
./blobattack-mac
```

## Build

Needs clang and lld (any host):

```sh
sh build.sh
```

## Source

```
src/game/       the Arduboy game (BLBA_AB.ino + headers), sound removed, intro spells OPENWRT
src/platform/   term.cpp      terminal, keyboard, timing, save file – talks to the Linux kernel directly
                term_mac.cpp  the same with the normal C library (macOS / desktop Linux)
                game_config.h which game: title, save file, source
                Arduino.h, Arduboy2.h, Sprites.h   the parts of the Arduino / Arduboy2 API the game uses
                materials.h, material_ids.h        colours and characters of the ASCII and COLOR views
```

term.cpp, term_mac.cpp, Arduino.h, Arduboy2.h and Sprites.h are the same for every game in OPENWRTGAMES.

## License

MIT, see [LICENSE](LICENSE).
