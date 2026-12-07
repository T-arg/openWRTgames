// VIRUS LQP-79 - materials for the ASCII and COLOR views (terminal edition)
// Every picture of the game gets a colour, a background and the characters that fill its solid parts.
// Included by term.cpp after the game, so the bitmaps are known here.
#ifndef MATERIALS_H
#define MATERIALS_H
struct Mat { uint8_t fg[3]; uint8_t bg[3]; uint8_t hasBg, region; const char *fill; };
static const Mat MATS[M_COUNT] = {
  /* NONE     */ { {240, 240, 235}, {0, 0, 0},      0, 0, "#" },
  /* TITLE    */ { {170, 240, 140}, {30, 70, 25}, 1, 0, "#" },
  /* TILES    */ { {120, 140, 170}, {30, 36, 50}, 1, 0, "#" },
  /* AMY      */ { {255, 150, 190}, {100, 40, 70}, 1, 0, "@" },
  /* ZOMBIE   */ { {140, 230, 90}, {35, 80, 20}, 1, 0, "%" },
  /* SURVIVOR */ { {110, 200, 255}, {25, 60, 100}, 1, 0, "&" },
  /* PICKUP   */ { {255, 220, 70}, {100, 80, 10}, 1, 0, "$" },
  /* EXIT     */ { {255, 140, 60}, {100, 50, 10}, 1, 0, "#" },
  /* HUD      */ { {255, 255, 255}, {0, 0, 0}, 0, 0, "#" },
  /* TEXT     */ { {255, 90, 80}, {90, 20, 15}, 1, 0, "#" },
  /* MENU     */ { {235, 255, 200}, {0, 0, 0}, 0, 0, "#" },
  /* LETTERS  */ { {255, 255, 255}, {0, 0, 0}, 0, 0, "#" },
  /* TARG     */ { {254, 250, 235}, {0, 0, 0}, 0, 0, "#" },
};
static const uint8_t BACKGROUND[3] = { 10, 12, 10 };

uint8_t matOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == titleScreen00 || bmp == titleScreen01) return M_AMY;
  if (bmp == titleScreen02 || bmp == titleScreen03) return M_TITLE;
  if (bmp == tileset) return M_TILES;
  if (bmp == playerAmy || bmp == playerAmyMask) return M_AMY;
  if (bmp == enemyZombie || bmp == enemyZombieMask || bmp == zombieTwo || bmp == zombieTwoMask) return M_ZOMBIE;
  if (bmp == survivor || bmp == survivorMask) return M_SURVIVOR;
  if (bmp == collectables_plus_mask || bmp == dotMask) return M_PICKUP;
  if (bmp == exitOpen || bmp == exitOpenMask || bmp == exitClosed || bmp == exitClosedMask) return M_EXIT;
  if (bmp == numbersTiny || bmp == numbersSmall_plus_mask || bmp == numbersBig || bmp == HUD_plus_mask || bmp == coolDownLine_plus_mask) return M_HUD;
  if (bmp == gameOver || bmp == textMayhem || bmp == textNormal || bmp == nextLevel || bmp == bonusPoints || bmp == pressKey || bmp == pause || bmp == youWon || bmp == help_plus_mask) return M_TEXT;
  if (bmp == menuText || bmp == jboxText || bmp == smallMask || bmp == madeBy00 || bmp == madeBy01 || bmp == madeBy02 || bmp == jbArrow) return M_MENU;
  if (bmp == arduboyWord) return M_LETTERS;
  if (bmp == T_arg) return M_TARG;
  return M_NONE;
}
// drawFlipped() in globals.h writes mirrored Amy and zombies straight into the screen
uint8_t flipMat(const unsigned char *img) {
  return (img >= playerAmy && img < playerAmy + sizeof(playerAmy)) ? M_AMY : M_ZOMBIE;
}
#endif
