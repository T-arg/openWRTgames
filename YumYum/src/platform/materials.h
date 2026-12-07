// YumYum - materials for the ASCII and COLOR views (terminal edition)
// Every picture of the game gets a colour, a background and the characters that fill its solid parts.
// Included by term.cpp after the game, so the bitmaps are known here.
#ifndef MATERIALS_H
#define MATERIALS_H
struct Mat { uint8_t fg[3]; uint8_t bg[3]; uint8_t hasBg, region; const char *fill; };
static const Mat MATS[M_COUNT] = {
  /* NONE     */ { {245, 245, 240}, {0, 0, 0},      0, 0, "#" },
  /* WALL     */ { {90, 140, 255},  {18, 30, 95},   1, 0, "#" },
  /* FLOOR    */ { {60, 60, 90},    {0, 0, 0},      0, 0, "." },
  /* YUM      */ { {255, 225, 40},  {110, 85, 0},   1, 0, "@" },
  /* GHOST0   */ { {255, 70, 60},   {110, 20, 20},  1, 0, "M" },
  /* GHOST1   */ { {255, 150, 210}, {105, 40, 80},  1, 0, "M" },
  /* GHOST2   */ { {70, 230, 240},  {15, 85, 95},   1, 0, "M" },
  /* GHOST3   */ { {255, 170, 60},  {105, 60, 10},  1, 0, "M" },
  /* SCARED   */ { {120, 120, 255}, {25, 25, 120},  1, 0, ":" },
  /* EYES     */ { {255, 255, 255}, {30, 40, 140},  0, 0, "o" },
  /* DOT      */ { {255, 220, 190}, {0, 0, 0},      0, 0, "o" },
  /* BIGBALL  */ { {255, 240, 210}, {100, 80, 60},  1, 0, "O" },
  /* FRUIT0   */ { {255, 60, 80},   {100, 15, 25},  1, 0, "%" },
  /* FRUIT1   */ { {255, 160, 40},  {100, 55, 0},   1, 0, "%" },
  /* FRUIT2   */ { {140, 230, 80},  {35, 85, 20},   1, 0, "%" },
  /* FRUIT3   */ { {200, 110, 255}, {70, 25, 100},  1, 0, "%" },
  /* SPRING   */ { {120, 255, 140}, {20, 90, 35},   1, 0, "S" },
  /* BOMB     */ { {255, 110, 60},  {70, 25, 15},   1, 0, "*" },
  /* DOTSUP   */ { {255, 120, 255}, {90, 20, 90},   1, 0, "o" },
  /* BLAST    */ { {255, 200, 80},  {0, 0, 0},      0, 0, "*" },
  /* DIGITS   */ { {255, 255, 255}, {0, 0, 0},      0, 0, "#" },
  /* PAUSE    */ { {255, 230, 90},  {0, 0, 0},      0, 0, "#" },
  /* GAMEOVER */ { {255, 160, 50},  {90, 40, 0},    1, 0, "#" },
  /* LOGO     */ { {255, 225, 40},  {120, 70, 0},   1, 0, "#" },
  /* SPARK    */ { {255, 245, 160}, {0, 0, 0},      0, 0, "*" },
  /* MENU     */ { {255, 220, 90},  {0, 0, 0},      0, 0, "#" },
  /* LETTERS  */ { {255, 255, 255}, {0, 0, 0},      0, 0, "#" },
  /* TARG     */ { {254, 250, 235}, {0, 0, 0},      0, 0, "#" },
};
static const uint8_t BACKGROUND[3] = { 8, 8, 16 };

uint8_t matOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == wallTiles_plus_mask) return M_WALL;
#if FLOOR_GRID
  if (bmp == floorTile_plus_mask) return M_FLOOR;
#endif
  if (bmp == pageSheet) return M_YUM;
  if (bmp == gpHead) return f ? M_SCARED : ghostTint;
  if (bmp == gpBase) return f >= 4 ? M_SCARED : ghostTint;
  if (bmp == gpEyes) return M_EYES;
  if (bmp == littleBalls_plus_mask) return M_DOT;
  if (bmp == bigBall_plus_mask) return M_BIGBALL;
  if (bmp == fruit_plus_mask) return M_FRUIT0 + (f & 3);
  if (bmp == spring_plus_mask) return M_SPRING;
  if (bmp == bomb_plus_mask) return M_BOMB;
  if (bmp == dots_plus_mask) return M_DOTSUP;
  if (bmp == digits_plus_mask) return M_DIGITS;
  if (bmp == pause_plus_mask) return M_PAUSE;
  if (bmp == gameOver_plus_mask) return M_GAMEOVER;
  if (bmp == titleLogo_plus_mask) return M_LOGO;
  if (bmp == titleSmall_plus_mask) return M_SPARK;
  if (bmp == menuWords || bmp == level_easy || bmp == level_normal || bmp == level_hard || bmp == text_created) return M_MENU;
  if (bmp == arduboyLetters) return M_LETTERS;
  if (bmp == T_arg) return M_TARG;
  return M_NONE;
}
#endif
