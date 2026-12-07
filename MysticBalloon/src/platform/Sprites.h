#ifndef SPRITES_H
#define SPRITES_H
// Same drawing as the Arduboy2 Sprites class, clipped to the screen:
// drawSelfMasked (OR), drawOverwrite (whole bytes replaced), drawErase (clears the set pixels), drawPlusMask.
// Terminal edition: every lit pixel also remembers which picture drew it (its material), for the ASCII view.
#include "Arduboy2.h"
class Sprites {
  enum { SELF, PLUS, OVER, ERASE };
  static void put(int x, int y, const uint8_t *src, uint8_t step, uint8_t w, uint8_t pages, uint8_t mode, uint8_t mat) {
    uint8_t *buf = arduboy.getBuffer();
    int sh = y & 7, page = y >> 3;
    for (uint8_t pg = 0; pg < pages; pg++)
      for (uint8_t c = 0; c < w; c++) {
        int sx = x + c;
        if (sx < 0 || sx > 127) continue;
        const uint8_t *q = src + (pg * w + c) * step;
        uint16_t s = (uint16_t)q[0] << sh;
        uint16_t m = mode == PLUS ? (uint16_t)q[1] << sh : mode == OVER ? (uint16_t)0xFF << sh : 0;
        if (mode == ERASE) { m = s; s = 0; }
        int d = page + pg;
        if (d >= 0 && d < 8) { uint8_t *b = buf + d * 128 + sx; *b = (*b & ~(uint8_t)m) | (uint8_t)s; gfxTagByte(d, sx, (uint8_t)s, mat); }
        if (sh && d + 1 >= 0 && d + 1 < 8) { uint8_t *b = buf + (d + 1) * 128 + sx; *b = (*b & ~(uint8_t)(m >> 8)) | (uint8_t)(s >> 8); gfxTagByte(d + 1, sx, (uint8_t)(s >> 8), mat); }
      }
  }
 public:
  void drawSelfMasked(int16_t x, int16_t y, const uint8_t *bmp, uint8_t f) {
    uint8_t w = bmp[0], pages = (bmp[1] + 7) >> 3;
    put(x, y, bmp + 2 + f * w * pages, 1, w, pages, SELF, matOf(bmp, f));
  }
  void drawOverwrite(int16_t x, int16_t y, const uint8_t *bmp, uint8_t f) {
    uint8_t w = bmp[0], pages = (bmp[1] + 7) >> 3;
    put(x, y, bmp + 2 + f * w * pages, 1, w, pages, OVER, matOf(bmp, f));
  }
  void drawErase(int16_t x, int16_t y, const uint8_t *bmp, uint8_t f) {
    uint8_t w = bmp[0], pages = (bmp[1] + 7) >> 3;
    put(x, y, bmp + 2 + f * w * pages, 1, w, pages, ERASE, 0);
  }
  void drawPlusMask(int16_t x, int16_t y, const uint8_t *bmp, uint8_t f) {
    uint8_t w = bmp[0], pages = (bmp[1] + 7) >> 3;
    put(x, y, bmp + 2 + f * w * pages * 2, 2, w, pages, PLUS, matOf(bmp, f));
  }
};
#endif
