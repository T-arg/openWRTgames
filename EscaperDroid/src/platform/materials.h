// Escaper Droid - materials for the ASCII colour view (terminal edition)
// Every picture of the game gets a colour, a background and the characters that fill its solid parts.
// Included by term.cpp after the game, so the bitmaps are known here.
#ifndef MATERIALS_H
#define MATERIALS_H
struct Mat { uint8_t fg[3]; uint8_t bg[3]; uint8_t hasBg, region; const char *fill; };
static const Mat MATS[M_COUNT] = {
  /* NONE        */ { {235, 235, 235}, {0, 0, 0},     0, 0, "#" },
  /* FLOOR       */ { {240, 222, 190}, {74, 58, 50},  1, 0, "." },
  /* BOX         */ { {240, 165, 80},  {85, 45, 15},  1, 0, "#" },
  /* SPIKE       */ { {255, 90, 80},   {90, 20, 20},  1, 0, "#" },
  /* PYRAMID     */ { {215, 120, 240}, {65, 25, 80},  1, 0, "#" },
  /* PIT         */ { {90, 80, 80},    {20, 18, 18},  1, 0, "#" },
  /* EXIT        */ { {130, 240, 130}, {20, 70, 25},  1, 0, "#" },
  /* EN_BOX      */ { {255, 120, 80},  {85, 40, 26},  1, 0, "%" },
  /* EN_FLYER    */ { {255, 210, 70},  {85, 70, 23},  1, 0, "%" },
  /* EN_MOVER    */ { {240, 100, 220}, {80, 33, 73},  1, 0, "%" },
  /* EN_SHOOTER  */ { {255, 80, 80},   {85, 26, 26},  1, 0, "%" },
  /* DROID       */ { {110, 230, 255}, {20, 70, 95},  1, 0, "@" },
  /* OBJECT      */ { {255, 210, 100}, {90, 60, 15},  1, 0, "*" },
  /* WALL        */ { {150, 170, 200}, {30, 36, 52},  1, 0, "#" },
  /* DOOR        */ { {235, 185, 100}, {80, 50, 15},  1, 0, "H" },
  /* DOOR_CLOSED */ { {255, 100, 80},  {90, 25, 20},  1, 0, "#" },
  /* BEAM        */ { {130, 255, 225}, {0, 0, 0},     0, 0, ":" },
  /* HUD         */ { {255, 205, 80},  {0, 0, 0},     0, 0, "#" },
  /* HUD_WHITE   */ { {255, 255, 255}, {0, 0, 0},     0, 0, "#" },
  /* HUD_BLACK   */ { {160, 160, 185}, {0, 0, 0},     0, 0, "#" },
  /* FONT        */ { {255, 230, 160}, {0, 0, 0},     0, 0, "#" },
  /* SELECTOR    */ { {110, 230, 255}, {0, 0, 0},     0, 0, "#" },
  /* LOGO        */ { {255, 175, 70},  {80, 40, 10},  1, 0, "#" },
  /* LETTERS     */ { {255, 255, 255}, {0, 0, 0},     0, 0, "#" },
  /* TARG        */ { {254, 250, 235}, {0, 0, 0},     0, 0, "#" },
};
static const uint8_t BACKGROUND[3] = { 12, 10, 14 };

uint8_t matOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == floorTile_plus_mask) { static const uint8_t k[8] = { M_FLOOR, M_BOX, M_SPIKE, M_PYRAMID, M_PIT, M_EXIT, M_EXIT, M_EXIT }; return k[f & 7]; }
  if (bmp == enemies_plus_mask) return M_EN_BOX + ((f >> 2) & 3);
  if (bmp == droid_plus_mask) return M_DROID;
  if (bmp == elements_plus_mask) return M_OBJECT;
  if (bmp == wallPartsV3) return M_WALL;
  if (bmp == doorPostBig_plus_mask || bmp == doorPostSmall_plus_mask || bmp == doorLintel_plus_mask) return M_DOOR;
  if (bmp == doorClossed_plus_mask) return M_DOOR_CLOSED;
  if (bmp == transportBeams_plus_mask) return M_BEAM;
  if (bmp == hudWhiteCard) return M_HUD_WHITE;
  if (bmp == hudBlackCard) return M_HUD_BLACK;
  if (bmp == hudLife || bmp == hudBullet || bmp == hudMask_plus_mask) return M_HUD;
  if (bmp == font) return M_FONT;
  if (bmp == selector_plus_mask) return M_SELECTOR;
  if (bmp == escaperDroid) return M_LOGO;
  if (bmp == arduboyLetters) return M_LETTERS;
  if (bmp == T_arg) return M_TARG;
  return M_NONE;
}
#endif
