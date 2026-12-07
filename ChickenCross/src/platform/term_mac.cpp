// OpenWrt games - terminal edition (shared by every game; the game itself is chosen in game_config.h)
// Runs the Arduboy game code in a text terminal (for example over SSH on an OpenWrt router).
// The 128x64 screen is shown as coloured ASCII art, as black-and-white half blocks (one character = 2 pixels),
// or as half blocks in colour; the game needs a window of at least 128 x 32 characters.
//
// This is the version with the normal C library, for macOS (and any desktop Linux).
// term.cpp is the same program without a C library, for the router.
//
// Build and run on a Mac (needs the Xcode command line tools; macOS offers to install them the first time):
//   clang++ -std=c++17 -O2 -w -Isrc/platform src/platform/term_mac.cpp -o game-mac && ./game-mac
//
// Keys:  arrows = d-pad    a x s e = A button    b c d r = B button    q or Esc = quit
//        v = view: ASCII / B-W / COLOR           ENTER starts the game from the key screen

#include "game_config.h"
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <time.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "Arduboy2.h"

// ---------------------------------------------------------------- system calls (C library: macOS and Linux)

// ---------------------------------------------------------------- output buffer
static char out[64 * 1024];
static uint32_t outLen;
static void flush() {
  uint32_t done = 0;
  while (done < outLen) {
    long n = write(1, out + done, outLen - done);
    if (n <= 0) { if (errno == EINTR || errno == EAGAIN) continue; break; }   // EINTR / EAGAIN: try again
    done += n;
  }
  outLen = 0;
}
static void puts_(const char *s) { while (*s) { if (outLen >= sizeof out - 8) flush(); out[outLen++] = *s++; } }
static void putn(uint32_t v) { char t[12]; int i = 0; do { t[i++] = '0' + v % 10; v /= 10; } while (v); while (i) out[outLen++] = t[--i]; }
static void moveTo(uint32_t row, uint32_t col) { puts_("\x1b["); putn(row); puts_(";"); putn(col); puts_("H"); }

// ---------------------------------------------------------------- time
static uint32_t ms() {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return (uint32_t)t.tv_sec * 1000u + (uint32_t)(t.tv_nsec / 1000000);
}
static void sleepMs(uint32_t m) {
  if (!m) return;
  struct timespec t = { (time_t)(m / 1000), (long)(m % 1000) * 1000000 };
  nanosleep(&t, 0);
}
uint32_t term_millis() { return ms(); }
uint32_t millis() { return ms(); }
void delay(uint32_t m) { sleepMs(m); }
uint32_t micros() {          // some games seed their random generator with this
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return (uint32_t)t.tv_sec * 1000000u + (uint32_t)(t.tv_nsec / 1000);
}

// ---------------------------------------------------------------- EEPROM (a 1 KB save file)
static uint8_t eeprom[1024];
static char savePath[256];
uint8_t eeprom_read(int a) { return (a >= 0 && a < 1024) ? eeprom[a] : 0xFF; }
void eeprom_write(int a, uint8_t v) {
  if (a < 0 || a >= 1024 || eeprom[a] == v) return;
  eeprom[a] = v;
  int fd = open(savePath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd >= 0) { if (write(fd, eeprom, sizeof eeprom)) {} close(fd); }
}
static void eepromLoad() {
  memset(eeprom, 0xFF, sizeof eeprom);
  int fd = open(savePath, O_RDONLY);
  if (fd >= 0) { if (read(fd, eeprom, sizeof eeprom)) {} close(fd); }
}

// ---------------------------------------------------------------- keyboard
// Terminals normally only send "key went down" (and auto-repeat), never "key went up". A button therefore
// stays held for a short time after each key event. Terminals that speak the kitty keyboard protocol
// (iTerm2, kitty, Ghostty, WezTerm, foot) also send real key-up events; then the timing guess is not needed.
// ---------------------------------------------------------------- ASCII colour view
// Default view: the screen as coloured text characters. Lines become / \ | - _ . ' (the slanted isometric edges
// turn into '-._ steps), solid parts are filled with the characters of their material (materials.h), and every
// picture keeps its own colour. V switches to the pixel view (half blocks, black and white) and back.
uint8_t gfxTag[64][128];
uint8_t gfxPrim;
enum { VIEW_ASCII, VIEW_BW, VIEW_COLOR, VIEW_COUNT };
static uint8_t view = VIEW_ASCII;
static bool asciiFrame(const uint8_t *buf);    // after the game (needs materials.h)
static void colorFrame(const uint8_t *buf);
static void viewToggle();
static uint64_t shownA[32][128];             // char | fg << 8 | bg << 32 of what is on screen (ASCII view)
static uint64_t curColA = ~0ull;

static bool kitty;
static uint8_t held;                 // buttons held (kitty mode: exact key down / key up)
static bool quit, enterHit;
static uint32_t escAt;

// Legacy terminals (Apple Terminal, most SSH clients) only send "key went down" plus auto-repeat.
// D-pad: a direction stays held while repeat events keep coming. The game learns this Mac's own
// key-repeat timing (the delay before repeating starts and the repeat rate) from your key presses,
// so holding walks without stutter and letting go stops quickly.
// A / B: every key press is one short, clean press, so quick taps all count and a held key does not
// fire again and again.
static uint32_t until[8], firstAt[8], lastAt[8], firstPrev[8];
static uint8_t retrig[8];             // d-pad: let go for one frame (a new tap of a key that is still held)
static uint8_t events[8];            // events seen in the current hold (1 = only the first press so far)
static uint32_t repDelay = 300;      // learned: ms before a held key starts repeating
static bool delayKnown;              // repDelay has been measured on this computer
static uint32_t repRate = 60;        // learned: ms between repeats
static uint8_t pulse[8], pending[8]; // A/B: frames left of the current press, taps waiting
// the learned timing is kept in the save file (bytes 1020-1022, outside the part of the EEPROM the game uses)
static void keyTimingSave() { eeprom_write(1020, (uint8_t)((repDelay + 2) / 4)); eeprom_write(1021, (uint8_t)repRate); eeprom_write(1022, 0xED); }
static void keyTimingLoad() { if (eeprom[1022] == 0xED) { repDelay = eeprom[1020] * 4; repRate = eeprom[1021]; delayKnown = true; } }
#define PULSE_FRAMES 2

static uint8_t bitOf(uint8_t mask) { uint8_t i = 0; while (!(mask & 1)) { mask >>= 1; i++; } return i; }
static uint32_t clampU(uint32_t v, uint32_t lo, uint32_t hi) { return v < lo ? lo : v > hi ? hi : v; }

static void keyEvent(uint8_t button, int event) {      // event: 1 press, 2 repeat, 3 release
  if (!button) return;
  uint8_t i = bitOf(button);
  uint32_t now = ms();
  if (kitty) { if (event == 3) held &= ~button; else held |= button; return; }
  bool dpad = button & (UP_BUTTON | DOWN_BUTTON | LEFT_BUTTON | RIGHT_BUTTON);
  uint32_t since = now - lastAt[i];
  // Is this event the key repeating (it is being held), or a new press?
  // The first repeat comes repDelay after the press (to within a few ms), the next ones every repRate. Once the delay
  // is known, only an event that fits it that closely counts as the first repeat, so quick taps are never swallowed.
  // Until then every event is a new press; a hold is recognised afterwards by its fast repeats (below).
  uint32_t off = since > repDelay ? since - repDelay : repDelay - since;
  bool repeat = false;
  if (events[i] == 1) repeat = delayKnown && off < 20 + repDelay / 32;
  else if (events[i] > 1) repeat = since < repRate * 2 + 40;
  // Not learned yet (or the setting changed): a "new press" followed at once by a fast event was really the first
  // repeat of a held key. Learn the delay from it and carry on as a hold.
  uint32_t gap = lastAt[i] - firstPrev[i];
  if (!repeat && events[i] == 1 && firstPrev[i] && since < 150 && since < gap / 2 && gap >= 200 && gap <= 900) {
    if (dpad) { repDelay = gap; repRate = clampU(since, 15, 200); delayKnown = true; keyTimingSave(); }
    repeat = true;
    events[i] = 2;
  }
  if (repeat) {
    if (dpad && events[i] == 1) { repDelay = clampU(since, 120, 900); keyTimingSave(); }   // refine the delay
    else if (dpad && events[i] == 2) { repRate = clampU(since, 15, 200); keyTimingSave(); }  // refine the rate
    if (events[i] < 255) events[i]++;
  } else {
    firstPrev[i] = (events[i] && now - firstAt[i] < 1000) ? firstAt[i] : 0;
    events[i] = 1; firstAt[i] = now;
  }
  lastAt[i] = now;
  if (dpad) {
    for (uint8_t b = 4; b < 8; b++) if (b != i) { until[b] = 0; events[b] = 0; }   // a new direction lets go of the old one
    if (!repeat && until[i] > now) retrig[i] = 1;     // a new tap while still held: let go for one frame, so it counts
    until[i] = now + (repeat ? repRate + repRate / 2 + 15 : repDelay + 40);
  } else if (!repeat && pending[i] < 3) pending[i]++;                                // A / B: one press per tap
}
static uint8_t buttonForChar(uint32_t c) {
  switch (c) {
    case 'a': case 'A': case 'x': case 'X': case 's': case 'S': case 'e': case 'E': return A_BUTTON;
    case 'b': case 'B': case 'c': case 'C': case 'd': case 'D': case 'r': case 'R': return B_BUTTON;
  }
  return 0;
}
static uint8_t buttonForArrow(char f) {
  switch (f) { case 'A': return UP_BUTTON; case 'B': return DOWN_BUTTON; case 'C': return RIGHT_BUTTON; case 'D': return LEFT_BUTTON; }
  return 0;
}

static uint8_t inbuf[512];
static uint32_t inLen;
static void readKeys() {
  long n = read(0, inbuf + inLen, sizeof inbuf - inLen);
  if (n > 0) inLen += n;
  uint32_t i = 0;
  while (i < inLen) {
    uint8_t c = inbuf[i];
    if (c == 0x1b) {
      if (i + 1 >= inLen) {                                          // a lone ESC is the Esc key - unless the rest
        if (!escAt) escAt = ms();                                    // of an arrow key is still on its way
        else if (ms() - escAt > 60) { quit = true; escAt = 0; i++; continue; }
        break;
      }
      escAt = 0;
      uint8_t k = inbuf[i + 1];
      if (k != '[' && k != 'O') { quit = true; i += 1; continue; }   // Esc followed by another key
      uint32_t j = i + 2;                                            // CSI / SS3: params then a final byte
      while (j < inLen && (inbuf[j] < 0x40 || inbuf[j] > 0x7e)) j++;
      if (j >= inLen) break;                                         // incomplete: wait for the rest
      char fin = inbuf[j];
      // parse "p1[:x];p2[:event]..."
      uint32_t p[4] = {0, 0, 0, 0}, ev = 1; int pi = 0, sub = 0; bool query = false;
      for (uint32_t q = i + 2; q < j; q++) {
        uint8_t d = inbuf[q];
        if (d == '?') query = true;
        else if (d >= '0' && d <= '9') { if (sub == 0 && pi < 4) p[pi] = p[pi] * 10 + (d - '0'); else if (sub == 1 && pi == 1) ev = ev * 10 + (d - '0'); }
        else if (d == ';') { pi++; sub = 0; }
        else if (d == ':') { sub++; if (sub == 1 && pi == 1) ev = 0; }
      }
      if (ev == 0) ev = 1;
      if (query && fin == 'u') kitty = true;                         // reply to our kitty-protocol query
      else if (fin == 'u') {                                         // kitty: CSI code ; mods:event u
        uint32_t mods = p[1] ? p[1] - 1 : 0;
        if ((p[0] == 'c' && (mods & 4)) || p[0] == 'q' || p[0] == 'Q' || p[0] == 27) quit = true;
        else if ((p[0] == 'v' || p[0] == 'V') && ev == 1) viewToggle();
        else if (p[0] == 13) { if (ev == 1) enterHit = true; }
        else keyEvent(buttonForChar(p[0]), ev);
      } else if (fin >= 'A' && fin <= 'D') keyEvent(buttonForArrow(fin), ev);
      i = j + 1;
      continue;
    }
    if (c == 3 || c == 'q' || c == 'Q') quit = true;
    else if (c == 'v' || c == 'V') viewToggle();
    else if (c == '\r' || c == '\n') enterHit = true;
    else keyEvent(buttonForChar(c), 1);
    i++;
  }
  if (i >= inLen) inLen = 0;
  else { memmove(inbuf, inbuf + i, inLen - i); inLen -= i; }
}

uint8_t term_buttons() {          // called once per frame (pollButtons)
  readKeys();
  if (kitty) return held;
  uint32_t now = ms();
  uint8_t b = 0;
  for (uint8_t i = 0; i < 8; i++) {
    if (i >= 4) { if (retrig[i]) retrig[i] = 0; else if (until[i] > now) b |= 1 << i; continue; }   // d-pad
    // A / B: each tap = pressed for PULSE_FRAMES frames, then up for one frame (so the next tap is new)
    if (pulse[i] == 0x80) pulse[i] = 0;
    else if (pulse[i]) { b |= 1 << i; if (--pulse[i] == 0) pulse[i] = 0x80; }
    else if (pending[i]) { pending[i]--; b |= 1 << i; pulse[i] = PULSE_FRAMES > 1 ? PULSE_FRAMES - 1 : 0x80; }
  }
  return b;
}

// ---------------------------------------------------------------- screen
static const char *HALF[4] = { " ", "\xE2\x96\x80", "\xE2\x96\x84", "\xE2\x96\x88" };  // " ", ▀, ▄, █
static uint8_t shown[32][128];
static bool fullRedraw = true;
static uint32_t rows0, cols0, termRows, termCols;
static bool tooSmall;

static void checkSize() {
  struct winsize w; memset(&w, 0, sizeof w);
  ioctl(1, TIOCGWINSZ, &w);
  if (!w.ws_col) { w.ws_col = 128; w.ws_row = 32; }
  if (w.ws_col != termCols || w.ws_row != termRows) { termCols = w.ws_col; termRows = w.ws_row; fullRedraw = true; }
  tooSmall = termCols < 128 || termRows < 32;
  cols0 = tooSmall ? 1 : (termCols - 128) / 2 + 1;
  rows0 = tooSmall ? 1 : (termRows - 32) / 2 + 1;
}

void term_display(const uint8_t *buf) {
  static uint32_t frames;
  if ((frames++ & 15) == 0) checkSize();
  puts_("\x1b[?2026h");                                        // synchronized update (no tearing where supported)
  if (fullRedraw) {
    puts_("\x1b[0m\x1b[97;40m\x1b[2J"); memset(shown, 0xFF, sizeof shown); fullRedraw = false;
    memset(shownA, 0xFF, sizeof shownA); curColA = ~0ull;
  }
  if (tooSmall) {
    moveTo(1, 1);
    puts_("\x1b[2K" GAME_TITLE " needs a window of at least 128 x 32 characters. Now: ");
    putn(termCols); puts_(" x "); putn(termRows); puts_(". Make the window bigger or the font smaller (Cmd -).");
  } else if (view != VIEW_BW) {
    if (view == VIEW_ASCII) asciiFrame(buf); else colorFrame(buf);
    puts_("\x1b[0m\x1b[97;40m"); curColA = ~0ull;
  } else {
    for (uint32_t r = 0; r < 32; r++) {
      const uint8_t *page = buf + (r >> 2) * 128;
      uint8_t sh = (r & 3) * 2;
      int32_t cursor = -1;
      for (uint32_t x = 0; x < 128; x++) {
        uint8_t v = (page[x] >> sh) & 3;
        if (shown[r][x] == v) continue;
        if (cursor != (int32_t)x) moveTo(rows0 + r, cols0 + x);
        puts_(HALF[v]);
        shown[r][x] = v;
        cursor = x + 1;
      }
    }
  }
  puts_("\x1b[?2026l");
  flush();
}

void restoreTerminal();
static void quitNow() {                        // leave the screen as it was and stop
  puts_("\x1b[<u\x1b[0m\x1b[2J\x1b[H\x1b[?25h\x1b[?1049l");
  flush();
  restoreTerminal();
  exit(0);
}
void term_quit() { quitNow(); }
static uint32_t nextFrameAt;
void term_frame_wait(uint8_t rate) {
  uint32_t period = 1000 / (rate ? rate : 60);
  uint32_t now = ms();
  if (!nextFrameAt || (int32_t)(now - nextFrameAt) > 200) nextFrameAt = now;   // first frame, or we fell far behind
  if ((int32_t)(nextFrameAt - now) > 0) sleepMs(nextFrameAt - now);
  nextFrameAt += period;
  if (quit) quitNow();
}

// ---------------------------------------------------------------- the game itself (unchanged source)
#define pause arduboy_game_pause     // (macOS already has a pause(); the games use the name for a picture)
#include GAME_SOURCE

// ---------------------------------------------------------------- ASCII colour view (needs the game's materials)
#include "materials.h"

static inline uint32_t rgb(const uint8_t c[3]) { return (uint32_t)c[0] << 16 | (uint32_t)c[1] << 8 | c[2]; }
static inline uint8_t litAt(const uint8_t *buf, int x, int y) {
  return (x >= 0 && x < 128 && y >= 0 && y < 64) ? (buf[(y >> 3) * 128 + x] >> (y & 7)) & 1 : 0;
}
static char shapeAt(const uint8_t *buf, int x, int y0) {
  #define I(xx, yy) litAt(buf, xx, yy)
  uint8_t t = I(x, y0), b = I(x, y0 + 1);
  if (t && b) {
    bool ur = I(x + 1, y0 - 1) || I(x - 1, y0 + 2), ul = I(x - 1, y0 - 1) || I(x + 1, y0 + 2);
    if (ur && !ul) return '/';
    if (ul && !ur) return '\\';
    if (I(x - 1, y0) && I(x + 1, y0) && !(I(x, y0 - 1) && I(x, y0 + 2))) return '=';
    return '|';
  }
  if (t) return (I(x + 1, y0 + 1) || I(x - 1, y0 + 1)) ? '-' : '\'';
  return (I(x + 1, y0) || I(x - 1, y0)) ? '.' : '_';
  #undef I
}
static void putRGB(const char *pre, uint32_t c) { puts_(pre); putn(c >> 16); puts_(";"); putn((c >> 8) & 255); puts_(";"); putn(c & 255); puts_("m"); }
static bool asciiFrame(const uint8_t *buf) {
  static const uint32_t BG = rgb(BACKGROUND);
  for (uint32_t r = 0; r < 32; r++) {
    int y0 = r * 2;
    int32_t cursor = -1;
    for (int x = 0; x < 128; x++) {
      uint8_t t = litAt(buf, x, y0), b = litAt(buf, x, y0 + 1);
      uint8_t dt = !t ? gfxTag[y0][x] : (!b ? gfxTag[y0 + 1][x] : gfxTag[y0][x]);
      if (dt >= M_COUNT) dt = 0;
      uint32_t regbg = MATS[dt].region ? rgb(MATS[dt].bg) : BG;
      char ch; uint32_t fg, bg;
      if (!t && !b) { ch = ' '; fg = regbg; bg = regbg; }
      else {
        uint8_t lt = t ? gfxTag[y0][x] : gfxTag[y0 + 1][x];
        if (lt >= M_COUNT) lt = 0;
        const Mat &m = MATS[lt];
        fg = rgb(m.fg);
        bool full = true;
        for (int yy = y0 - 1; yy <= y0 + 2 && full; yy++)
          for (int xx = x - 1; xx <= x + 1; xx++) if (!litAt(buf, xx, yy)) { full = false; break; }
        if (full) {
          uint32_t n = 0; while (m.fill[n]) n++;
          ch = m.fill[(uint32_t)(x * 7 + r * 3 + x * r) % n];
          bg = m.hasBg ? rgb(m.bg) : regbg;
        } else {
          ch = shapeAt(buf, x, y0);
          bg = (t && b && m.hasBg) ? rgb(m.bg) : regbg;
        }
      }
      uint64_t v = (uint64_t)(uint8_t)ch | (uint64_t)fg << 8 | (uint64_t)bg << 32;
      if (shownA[r][x] == v) continue;
      if (cursor != x) moveTo(rows0 + r, cols0 + x);
      uint64_t col = v >> 8;
      if (col != curColA) {
        if (((curColA) & 0xFFFFFF) != fg || curColA == ~0ull) putRGB("\x1b[38;2;", fg);
        if (((curColA >> 24) & 0xFFFFFF) != bg || curColA == ~0ull) putRGB("\x1b[48;2;", bg);
        curColA = col;
      }
      char s[2] = { ch, 0 }; puts_(s);
      shownA[r][x] = v;
      cursor = x + 1;
    }
  }
  return true;
}
// COLOR view: the half blocks of the B-W view, every pixel in the colour of what drew it
static void colorFrame(const uint8_t *buf) {
  static const uint32_t BG = rgb(BACKGROUND);
  for (uint32_t r = 0; r < 32; r++) {
    int y0 = r * 2;
    int32_t cursor = -1;
    for (int x = 0; x < 128; x++) {
      uint32_t c[2];
      for (int k = 0; k < 2; k++) {
        uint8_t tg = gfxTag[y0 + k][x]; if (tg >= M_COUNT) tg = 0;
        if (litAt(buf, x, y0 + k)) c[k] = rgb(MATS[tg].fg);
        else c[k] = MATS[tg].region ? rgb(MATS[tg].bg) : BG;
      }
      uint64_t v = 1 | (uint64_t)c[0] << 8 | (uint64_t)c[1] << 32;
      if (shownA[r][x] == v) continue;
      if (cursor != x) moveTo(rows0 + r, cols0 + x);
      uint64_t col = v >> 8;
      if (col != curColA) {
        if ((curColA & 0xFFFFFF) != c[0] || curColA == ~0ull) putRGB("\x1b[38;2;", c[0]);
        if (((curColA >> 24) & 0xFFFFFF) != c[1] || curColA == ~0ull) putRGB("\x1b[48;2;", c[1]);
        curColA = col;
      }
      puts_("\xE2\x96\x80");                               // \u2580 : top pixel = foreground, bottom pixel = background
      shownA[r][x] = v;
      cursor = x + 1;
    }
  }
}
static void viewToggle() { view = (uint8_t)((view + 1) % VIEW_COUNT); eeprom_write(1023, view == VIEW_ASCII ? 0xFF : view); fullRedraw = true; }

// ---------------------------------------------------------------- start-up
static struct termios saved;
static bool haveSaved;
void restoreTerminal() { if (haveSaved) tcsetattr(0, TCSANOW, &saved); }

// ---------------------------------------------------------------- key screen (shown at start, ENTER plays)
static uint32_t ksLeft, ksTop;
static void ksText(uint32_t row, const char *colour, const char *text) {
  moveTo(ksTop + row, ksLeft); puts_(colour); puts_(text);
}
static void keyScreen() {
  static const char *BOX = "\x1b[38;2;120;110;140m", *TTL = "\x1b[1m\x1b[38;2;255;210;90m", *TXT = "\x1b[22m\x1b[38;2;225;225;225m",
                    *KEY = "\x1b[38;2;110;230;255m", *DIM = "\x1b[38;2;150;140;160m";
  uint32_t shownCols = 0, shownRows = 0;
  bool first = true;
  for (;;) {
    checkSize();
    if (first || termCols != shownCols || termRows != shownRows) {
      first = false; shownCols = termCols; shownRows = termRows;
      ksLeft = termCols > 52 ? (termCols - 52) / 2 + 1 : 1;
      ksTop = termRows > 16 ? (termRows - 16) / 2 + 1 : 1;
      puts_("\x1b[0m\x1b[2J");
      ksText(0, BOX, "\xE2\x95\xAD\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x95\xAE");
      for (uint32_t r = 1; r < 15; r++) { ksText(r, BOX, "\xE2\x94\x82"); moveTo(ksTop + r, ksLeft + 51); puts_("\xE2\x94\x82"); }
      ksText(15, BOX, "\xE2\x95\xB0\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x95\xAF");
      uint32_t tl = 0; while (GAME_TITLE[tl]) tl++;
      moveTo(ksTop + 2, ksLeft + 1 + (50 - tl) / 2); puts_(TTL); puts_(GAME_TITLE);
      moveTo(ksTop + 3, ksLeft + 19); puts_(TXT); puts_(DIM); puts_("for OpenWrt");
      ksText(5, TXT, "     UP DOWN LEFT RIGHT"); moveTo(ksTop + 5, ksLeft + 28); puts_(KEY); puts_("arrow keys");
      ksText(6, TXT, "     A button");           moveTo(ksTop + 6, ksLeft + 28); puts_(KEY); puts_("a  x  s  e");
      ksText(7, TXT, "     B button");           moveTo(ksTop + 7, ksLeft + 28); puts_(KEY); puts_("b  c  d  r");
      ksText(8, TXT, "     quit");               moveTo(ksTop + 8, ksLeft + 28); puts_(KEY); puts_("q  esc");
      ksText(9, TXT, "     view");               moveTo(ksTop + 9, ksLeft + 28); puts_(KEY); puts_("v  ASCII / B-W / COLOR");
      moveTo(ksTop + 11, ksLeft + 6);
      bool ok = termCols >= 128 && termRows >= 32;
      puts_(ok ? "\x1b[38;2;130;230;130m" : "\x1b[38;2;255;110;90m");
      puts_("window "); putn(termCols); puts_(" x "); putn(termRows);
      puts_(ok ? "   ok" : "   too small: needs 128 x 32");
      moveTo(ksTop + 13, ksLeft + 15); puts_(TTL); puts_("press ENTER to start");
      puts_("\x1b[0m");
      flush();
    }
    readKeys();
    if (quit) quitNow();
    if (enterHit) break;
    sleepMs(20);
  }
  enterHit = false;
  for (uint8_t i = 0; i < 8; i++) { until[i] = 0; events[i] = 0; pulse[i] = 0; pending[i] = 0; retrig[i] = 0; }
  held = 0;
  fullRedraw = true;
}

int main() {
  // save file: $HOME/GAME_SAVE  (or in the current folder when HOME is not set)
  const char *home = getenv("HOME");
  if (home && strlen(home) < 200) { strcpy(savePath, home); strcat(savePath, "/"); }
  strcat(savePath, GAME_SAVE);
  eepromLoad();
  keyTimingLoad();
  view = eeprom[1023] < VIEW_COUNT ? eeprom[1023] : VIEW_ASCII;

  if (tcgetattr(0, &saved) == 0) {
    haveSaved = true;
    struct termios raw = saved;
    raw.c_iflag &= ~(IXON | ICRNL | INLCR | BRKINT | ISTRIP);
    raw.c_lflag &= ~(ICANON | ECHO | ISIG | IEXTEN);
    raw.c_cc[VMIN] = 0;                                           // read never waits
    raw.c_cc[VTIME] = 0;
    tcsetattr(0, TCSANOW, &raw);
  }
  // alternate screen, hide cursor, ask for the kitty keyboard protocol (flags 1+2+8: key events incl. release)
  puts_("\x1b[?1049h\x1b[?25l\x1b[?u\x1b[>11u");
  flush();
  checkSize();
  keyScreen();
  setup();
  for (;;) loop();
}
