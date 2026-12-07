// BEGEMMED - materials for the ASCII and COLOR views (terminal edition)
// Every picture of the game gets a colour, a background and the characters that fill its solid parts.
// Included by term.cpp after the game, so the bitmaps are known here.
#ifndef MATERIALS_H
#define MATERIALS_H
struct Mat { uint8_t fg[3]; uint8_t bg[3]; uint8_t hasBg, region; const char *fill; };
static const Mat MATS[M_COUNT] = {
  /* NONE     */ { {240, 240, 235}, {0, 0, 0},      0, 0, "#" },
  /* SELECTOR */ { {255, 255, 255}, {0, 0, 0}, 0, 0, "#" },
  /* GEM1     */ { {255, 70, 70}, {85, 23, 23}, 1, 0, "@" },
  /* GEM2     */ { {255, 160, 40}, {85, 53, 13}, 1, 0, "%" },
  /* GEM3     */ { {255, 230, 60}, {85, 76, 20}, 1, 0, "*" },
  /* GEM4     */ { {90, 230, 90}, {30, 76, 30}, 1, 0, "#" },
  /* GEM5     */ { {70, 220, 240}, {23, 73, 80}, 1, 0, "O" },
  /* GEM6     */ { {90, 130, 255}, {30, 43, 85}, 1, 0, "&" },
  /* GEM7     */ { {200, 100, 255}, {66, 33, 85}, 1, 0, "$" },
  /* GEM8     */ { {240, 240, 250}, {80, 80, 83}, 1, 0, "+" },
  /* SPLASH   */ { {255, 200, 90}, {80, 50, 10}, 1, 0, "#" },
  /* MACHINE  */ { {215, 160, 90}, {70, 45, 20}, 1, 0, "=" },
  /* GAUGE    */ { {255, 90, 70}, {0, 0, 0}, 0, 0, "#" },
  /* SMOKE    */ { {170, 170, 180}, {0, 0, 0}, 0, 0, "~" },
  /* NUMBERS  */ { {255, 255, 255}, {0, 0, 0}, 0, 0, "#" },
  /* MENU     */ { {255, 225, 110}, {0, 0, 0}, 0, 0, "#" },
  /* LETTERS  */ { {255, 255, 255}, {0, 0, 0}, 0, 0, "#" },
  /* TARG     */ { {254, 250, 235}, {0, 0, 0}, 0, 0, "#" },
};
static const uint8_t BACKGROUND[3] = { 12, 10, 16 };

uint8_t matOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == gemsSmall_plus_mask) return f ? M_GEM1 + ((f - 1) & 7) : M_SELECTOR;
  if (bmp == splashScreen || bmp == title) return M_SPLASH;
  if (bmp == backGround || bmp == tubes || bmp == pump || bmp == gear || bmp == bellow || bmp == timerTube || bmp == timerMask) return M_MACHINE;
  if (bmp == gaugeNeedle) return M_GAUGE;
  if (bmp == smoke) return M_SMOKE;
  if (bmp == numbersSmall || bmp == numbersBig || bmp == numberMask) return M_NUMBERS;
  if (bmp == mainMenu || bmp == mainMenuTwo || bmp == jboxWords || bmp == gameWords || bmp == madeBy || bmp == selector_plus_mask) return M_MENU;
  if (bmp == arduboyLetters) return M_LETTERS;
  if (bmp == T_arg) return M_TARG;
  return M_NONE;
}
#endif
