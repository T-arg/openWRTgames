#ifndef ARDUBOY2_H
#define ARDUBOY2_H
#include "Arduino.h"
#define WIDTH  128
#define HEIGHT 64
#define BLACK 0
#define WHITE 1
#define LEFT_BUTTON  0x20
#define RIGHT_BUTTON 0x40
#define UP_BUTTON    0x80
#define DOWN_BUTTON  0x10
#define A_BUTTON     0x08
#define B_BUTTON     0x04
#define EEPROM_STORAGE_SPACE_START 16
#define EEPROM_AUDIO_ON_OFF 2

// Terminal edition: what drew every pixel (a material number, see materials.h), for the ASCII view.
// Sprites tag the pixels they set; code that writes straight into the buffer tags with gfxTagByte / gfxTagBand.
extern uint8_t gfxTag[64][128];
extern uint8_t gfxPrim;                     // material of pixels set with drawPixel / fillRect
uint8_t matOf(const uint8_t *bmp, uint8_t frame);
#include "material_ids.h"
static inline void gfxTagByte(int page, int x, uint8_t bits, uint8_t mat) {
  if (page < 0 || page > 7 || x < 0 || x > 127 || !bits) return;
  for (int b = 0; b < 8; b++) if (bits & (1 << b)) gfxTag[page * 8 + b][x] = mat;
}
static inline void gfxTagBand(int x, int y0, int h, uint8_t mat) {
  if (x < 0 || x > 127) return;
  for (int y = y0; y < y0 + h; y++) if (y >= 0 && y < 64) gfxTag[y][x] = mat;
}

// provided by term.cpp
uint8_t term_buttons();
void term_frame_wait(uint8_t rate);
void term_display(const uint8_t *buf);
uint8_t eeprom_read(int a);
void eeprom_write(int a, uint8_t v);
void term_quit();

struct Rect  { int16_t x, y; int16_t width, height; };
struct Point { int16_t x, y; };

struct EEPROMClass {
  uint8_t read(int a) { return eeprom_read(a); }
  void write(int a, uint8_t v) { eeprom_write(a, v); }
  void update(int a, uint8_t v) { if (eeprom_read(a) != v) eeprom_write(a, v); }
  template <typename T> T &get(int a, T &t) { uint8_t *p = (uint8_t *)&t; for (unsigned i = 0; i < sizeof(T); i++) p[i] = eeprom_read(a + i); return t; }
  template <typename T> const T &put(int a, const T &t) { const uint8_t *p = (const uint8_t *)&t; for (unsigned i = 0; i < sizeof(T); i++) update(a + i, p[i]); return t; }
};
static EEPROMClass EEPROM;

struct ArduboyAudio {
  void begin() {}
  void on()  { eeprom_write(EEPROM_AUDIO_ON_OFF, 0xAA); }
  void off() { eeprom_write(EEPROM_AUDIO_ON_OFF, 0x00); }
  bool enabled() { uint8_t v = eeprom_read(EEPROM_AUDIO_ON_OFF); return v == 0xAA || v == 0xFF; }
  void saveOnOff() {}
};

class Arduboy2Base {
 public:
  ArduboyAudio audio;
  uint8_t sBuffer[WIDTH * HEIGHT / 8];
  uint8_t currentButtons, previousButtons, eachFrameRate;
  uint16_t frameCount;
  void boot() { eachFrameRate = 60; }
  void setFrameRate(uint8_t r) { eachFrameRate = r; }
  bool nextFrame() { term_frame_wait(eachFrameRate); frameCount++; return true; }
  bool everyXFrames(uint8_t n) { return frameCount % n == 0; }
  void pollButtons() { previousButtons = currentButtons; currentButtons = term_buttons(); }
  bool pressed(uint8_t b) { return (currentButtons & b) == b; }
  bool justPressed(uint8_t b) { return !(previousButtons & b) && (currentButtons & b); }
  bool justReleased(uint8_t b) { return (previousButtons & b) && !(currentButtons & b); }
  uint8_t *getBuffer() { return sBuffer; }
  void clear() { memset(sBuffer, 0, sizeof sBuffer); memset(gfxTag, 0, sizeof gfxTag); }
  void display() { term_display(sBuffer); }
  void drawPixel(int16_t x, int16_t y, uint8_t color = WHITE) {
    if (x < 0 || x > WIDTH - 1 || y < 0 || y > HEIGHT - 1) return;
    uint8_t *b = &sBuffer[(y >> 3) * WIDTH + x];
    if (color) { *b |= 1 << (y & 7); gfxTag[y][x] = gfxPrim; } else *b &= ~(1 << (y & 7));
  }
  void fillRect(int16_t x, int16_t y, uint8_t w, uint8_t h, uint8_t color = WHITE) {
    for (int16_t i = x; i < x + w; i++)
      for (int16_t j = y; j < y + h; j++) drawPixel(i, j, color);
  }
  void drawRect(int16_t x, int16_t y, uint8_t w, uint8_t h, uint8_t color = WHITE) {
    fillRect(x, y, w, 1, color); fillRect(x, y + h - 1, w, 1, color);
    fillRect(x, y, 1, h, color); fillRect(x + w - 1, y, 1, h, color);
  }
  void drawFastHLine(int16_t x, int16_t y, uint8_t w, uint8_t color = WHITE) { fillRect(x, y, w, 1, color); }
  void drawFastVLine(int16_t x, int16_t y, uint8_t h, uint8_t color = WHITE) { fillRect(x, y, 1, h, color); }
  void fillScreen(uint8_t color) { memset(sBuffer, color ? 0xFF : 0, sizeof sBuffer); if (color) memset(gfxTag, gfxPrim, sizeof gfxTag); else memset(gfxTag, 0, sizeof gfxTag); }
  void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t color = WHITE) {
    int16_t dx = x1 > x0 ? x1 - x0 : x0 - x1, dy = y1 > y0 ? y0 - y1 : y1 - y0, sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1, e = dx + dy;
    for (;;) { drawPixel(x0, y0, color); if (x0 == x1 && y0 == y1) break; int16_t e2 = 2 * e; if (e2 >= dy) { e += dy; x0 += sx; } if (e2 <= dx) { e += dx; y0 += sy; } }
  }
  void drawCircle(int16_t x0, int16_t y0, uint8_t r, uint8_t color = WHITE) {
    int16_t f = 1 - r, ddx = 1, ddy = -2 * r, x = 0, y = r;
    drawPixel(x0, y0 + r, color); drawPixel(x0, y0 - r, color); drawPixel(x0 + r, y0, color); drawPixel(x0 - r, y0, color);
    while (x < y) {
      if (f >= 0) { y--; ddy += 2; f += ddy; }
      x++; ddx += 2; f += ddx;
      drawPixel(x0 + x, y0 + y, color); drawPixel(x0 - x, y0 + y, color); drawPixel(x0 + x, y0 - y, color); drawPixel(x0 - x, y0 - y, color);
      drawPixel(x0 + y, y0 + x, color); drawPixel(x0 - y, y0 + x, color); drawPixel(x0 + y, y0 - x, color); drawPixel(x0 - y, y0 - x, color);
    }
  }
  void fillCircle(int16_t x0, int16_t y0, uint8_t r, uint8_t color = WHITE) {
    for (int16_t y = -r; y <= r; y++) for (int16_t x = -r; x <= r; x++) if (x * x + y * y <= r * r + r) drawPixel(x0 + x, y0 + y, color);
  }
  bool notPressed(uint8_t b) { return (currentButtons & b) == 0; }
  bool anyPressed(uint8_t b) { return (currentButtons & b) != 0; }
  int cpuLoad() { return 0; }
  void exitToBootloader() { term_quit(); }
  static bool collide(Point p, Rect r) { return p.x >= r.x && p.x < r.x + r.width && p.y >= r.y && p.y < r.y + r.height; }
  static bool collide(Rect a, Rect b) { return !(b.x >= a.x + a.width || b.x + b.width <= a.x || b.y >= a.y + a.height || b.y + b.height <= a.y); }
  void initRandomSeed() { randomSeed(micros() * 2654435761u ^ millis()); }
};
class Arduboy2 : public Arduboy2Base {};
extern Arduboy2Base arduboy;
#include "Sprites.h"                    // (the Arduboy2 library includes it too)
#endif
