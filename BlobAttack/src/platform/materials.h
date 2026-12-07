// BlobAttack - materials for the ASCII and COLOR views (terminal edition)
// Every picture of the game gets a colour, a background and the characters that fill its solid parts.
// The blobs get their colour from their kind (BLIB, BLAB, BLUB, BLEB, BLOB). Included by term.cpp after the game.
#ifndef MATERIALS_H
#define MATERIALS_H
struct Mat { uint8_t fg[3]; uint8_t bg[3]; uint8_t hasBg, region; const char *fill; };
static const Mat MATS[M_COUNT] = {
  /* NONE     */ { {235, 235, 245}, {0, 0, 0},      0, 0, "#" },
  /* SPLASH   */ { {150, 210, 255}, {20, 45, 90},   1, 0, "#" },
  /* BLIB     */ { {255, 80, 90},   {110, 20, 30},  1, 0, "@" },
  /* BLAB     */ { {110, 230, 90},  {25, 90, 25},   1, 0, "@" },
  /* BLUB     */ { {90, 160, 255},  {20, 45, 120},  1, 0, "@" },
  /* BLEB     */ { {255, 220, 60},  {110, 85, 0},   1, 0, "@" },
  /* BLOB     */ { {210, 110, 255}, {75, 25, 110},  1, 0, "@" },
  /* ELF      */ { {250, 225, 205}, {105, 70, 60},  1, 0, "#" },
  /* ELFBG    */ { {150, 120, 110},  {0, 0, 0},      0, 0, ":" },
  /* SCORE    */ { {255, 255, 255}, {0, 0, 0},      0, 0, "#" },
  /* NEXT     */ { {220, 220, 235}, {0, 0, 0},      0, 0, "#" },
  /* SPEEDUP  */ { {255, 150, 50},  {100, 45, 0},   1, 0, "#" },
  /* CHAIN    */ { {255, 110, 220}, {100, 20, 80},  1, 0, "#" },
  /* POP      */ { {255, 250, 200}, {0, 0, 0},      0, 0, "*" },
  /* PAUSE    */ { {255, 230, 90},  {0, 0, 0},      0, 0, "#" },
  /* LOSE     */ { {255, 90, 70},   {90, 20, 10},   1, 0, "#" },
  /* MENU     */ { {255, 230, 120}, {0, 0, 0},      0, 0, "#" },
  /* SELECTOR */ { {255, 230, 120}, {90, 70, 20},   1, 0, "=" },
  /* BALL     */ { {255, 250, 230}, {0, 0, 0},      0, 0, "O" },
  /* TITLE    */ { {130, 220, 255}, {20, 60, 110},  1, 0, "#" },
  /* LETTERS  */ { {255, 255, 255}, {0, 0, 0},      0, 0, "#" },
  /* TARG     */ { {254, 250, 235}, {0, 0, 0},      0, 0, "#" },
};
static const uint8_t BACKGROUND[3] = { 10, 10, 18 };

static inline uint8_t blobMat(uint8_t kind) { return kind >= 1 && kind <= 5 ? M_BLIB + kind - 1 : M_NONE; }

uint8_t matOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == animatedBlobs) return blobMat(f >> 2);
  if (bmp == blobsBig || bmp == blobsSmall || bmp == blobsSmallInverted) return blobMat(f);
  if (bmp == elfNormalEyes || bmp == elfPauseHead_plus_mask || bmp == elfPauseBody_plus_mask || bmp == elfPauseWand_plus_mask ||
      bmp == elfStressHead_plus_mask || bmp == elfStressBody_plus_mask || bmp == elfStressWand_plus_mask) return M_ELF;
  if (bmp == elfBackground) return M_ELFBG;
  if (bmp == numbersSmall || bmp == scoreBackground) return M_SCORE;
  if (bmp == nextBlobs_plus_mask) return M_NEXT;
  if (bmp == speed_plus_mask || bmp == up_plus_mask) return M_SPEEDUP;
  if (bmp == chain_plus_mask) return M_CHAIN;
  if (bmp == blobPop_plus_mask) return M_POP;
  if (bmp == pauseWord) return M_PAUSE;
  if (bmp == youLose) return M_LOSE;
  if (bmp == madeBy) return M_MENU;
  if (bmp == selectorOne_plus_mask || bmp == selectorTwo_plus_mask) return M_SELECTOR;
  if (bmp == bouncingBall_plus_mask) return M_BALL;
  if (bmp == gameTitle) return M_TITLE;
  if (bmp == arduboyLetters) return M_LETTERS;
  if (bmp == T_arg) return M_TARG;
  return M_NONE;
}
#endif
