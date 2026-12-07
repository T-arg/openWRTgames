// ChickenCross - materials for the ASCII colour view (terminal edition)
// Every picture of the game gets a colour, a background and the characters that fill its solid parts.
// The ground (grass, road, water, runway) is drawn straight into the buffer; playfield.h tags it with the
// region materials. Included by term.cpp after the game, so the bitmaps are known here.
#ifndef MATERIALS_H
#define MATERIALS_H
struct Mat { uint8_t fg[3]; uint8_t bg[3]; uint8_t hasBg, region; const char *fill; };
static const Mat MATS[M_COUNT] = {
  /* NONE     */ { {245, 245, 240}, {0, 0, 0},     0, 0, "#" },
  /* GRASS    */ { {95, 175, 70},   {16, 42, 14},  1, 1, "  ,   \"    `  ,     '   " },
  /* ROAD     */ { {255, 230, 120}, {34, 34, 40},  1, 1, "=" },
  /* WATER    */ { {120, 200, 255}, {12, 36, 85},  1, 1, "~" },
  /* RUNWAY   */ { {240, 240, 240}, {44, 44, 50},  1, 1, "=" },
  /* DEAD     */ { {0, 0, 0},       {0, 0, 0},     1, 1, " " },
  /* LOGO     */ { {255, 200, 60},  {90, 40, 10},  1, 0, "#" },
  /* CHICKEN  */ { {255, 255, 245}, {90, 80, 70},  1, 0, "@" },
  /* CAR      */ { {255, 90, 80},   {110, 25, 25}, 1, 0, "#" },
  /* TRUCK    */ { {110, 170, 255}, {25, 45, 110}, 1, 0, "=" },
  /* LOG      */ { {215, 150, 80},  {80, 45, 20},  1, 0, "=" },
  /* LEAF     */ { {130, 230, 110}, {25, 70, 25},  1, 0, "o" },
  /* BUSH     */ { {70, 190, 80},   {15, 60, 20},  1, 0, "&%" },
  /* PLANE    */ { {225, 230, 240}, {70, 75, 85},  1, 0, "#" },
  /* WIND     */ { {200, 240, 255}, {0, 0, 0},     0, 0, "~" },
  /* CORN     */ { {255, 225, 70},  {90, 70, 10},  1, 0, "*" },
  /* EGG      */ { {255, 245, 220}, {90, 80, 60},  1, 0, "O" },
  /* HOURGLASS*/ { {255, 200, 80},  {80, 55, 10},  1, 0, "%" },
  /* MAGNET   */ { {255, 80, 80},   {90, 20, 20},  1, 0, "U" },
  /* GAMEOVER */ { {255, 160, 50},  {90, 40, 0},   1, 0, "#" },
  /* HUD      */ { {255, 255, 255}, {0, 0, 0},     0, 0, "#" },
  /* MENU     */ { {255, 220, 90},  {0, 0, 0},     0, 0, "#" },
  /* LETTERS  */ { {255, 255, 255}, {0, 0, 0},     0, 0, "#" },
  /* TARG     */ { {254, 250, 235}, {0, 0, 0},     0, 0, "#" },
};
static const uint8_t BACKGROUND[3] = { 12, 10, 14 };

uint8_t matOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == Chicken_plus_mask || bmp == chickenFlatSprite || bmp == titleChicken) return M_CHICKEN;
  if (bmp == carSprite) return M_CAR;
  if (bmp == truckSprite || bmp == truckRSprite) return M_TRUCK;
  if (bmp == log2Sprite || bmp == log3Sprite || bmp == log4Sprite) return M_LOG;
  if (bmp == leaf0Sprite || bmp == leaf1Sprite || bmp == leaf2Sprite || bmp == leaf3Sprite) return M_LEAF;
  if (bmp == bushSprite) return M_BUSH;
  if (bmp == planeSprite) return M_PLANE;
  if (bmp == windCalmSprite || bmp == windFly0Sprite || bmp == windFly1Sprite || bmp == windFly2Sprite) return M_WIND;
  if (bmp == cornSprite) return M_CORN;
  if (bmp == eggSprite) return M_EGG;
  if (bmp == hourSprite) return M_HOURGLASS;
  if (bmp == magnetSprite) return M_MAGNET;
  if (bmp == gameOver_plus_mask) return M_GAMEOVER;
  if (bmp == HUD_plus_mask) return M_HUD;
  if (bmp == menuWords || bmp == infoBy || bmp == infoCreated || bmp == infoJo3ri) return M_MENU;
  if (bmp == arduboyLetters) return M_LETTERS;
  if (bmp == T_arg) return M_TARG;
  return M_NONE;
}
#endif
