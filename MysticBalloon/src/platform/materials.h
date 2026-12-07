// MYSTIC BALLOON - materials for the ASCII and COLOR views (terminal edition)
// Every picture of the game gets a colour, a background and the characters that fill its solid parts.
// Included by term.cpp after the game, so the bitmaps are known here.
#ifndef MATERIALS_H
#define MATERIALS_H
struct Mat { uint8_t fg[3]; uint8_t bg[3]; uint8_t hasBg, region; const char *fill; };
static const Mat MATS[M_COUNT] = {
  /* NONE     */ { {240, 240, 235}, {0, 0, 0},      0, 0, "#" },
  /* TITLE    */ { {170, 150, 255}, {40, 30, 90}, 1, 0, "#" },
  /* BACKDROP */ { {70, 60, 120}, {0, 0, 0}, 0, 0, "." },
  /* WALL     */ { {140, 120, 220}, {45, 35, 95}, 1, 0, "#" },
  /* KID      */ { {255, 170, 140}, {100, 50, 40}, 1, 0, "@" },
  /* BALLOON  */ { {255, 80, 110}, {110, 20, 40}, 1, 0, "O" },
  /* WALKER   */ { {110, 230, 110}, {30, 80, 30}, 1, 0, "%" },
  /* FAN      */ { {180, 200, 220}, {0, 0, 0}, 0, 0, "=" },
  /* SPIKES   */ { {230, 230, 240}, {0, 0, 0}, 0, 0, "^" },
  /* KEY      */ { {255, 215, 60}, {100, 75, 0}, 1, 0, "$" },
  /* COIN     */ { {255, 225, 80}, {100, 80, 10}, 1, 0, "o" },
  /* DOOR     */ { {220, 150, 80}, {80, 45, 15}, 1, 0, "#" },
  /* BADGE    */ { {255, 210, 90}, {90, 60, 10}, 1, 0, "#" },
  /* FACES    */ { {255, 255, 255}, {0, 0, 0}, 0, 0, "#" },
  /* HUD      */ { {255, 255, 255}, {0, 0, 0}, 0, 0, "#" },
  /* MENU     */ { {255, 230, 140}, {0, 0, 0}, 0, 0, "#" },
  /* LETTERS  */ { {255, 255, 255}, {0, 0, 0}, 0, 0, "#" },
  /* TARG     */ { {254, 250, 235}, {0, 0, 0}, 0, 0, "#" },
};
static const uint8_t BACKGROUND[3] = { 10, 8, 22 };

uint8_t matOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == tileSetTwo) return f == 16 ? M_BACKDROP : M_WALL;
  if (bmp == elements) return f == 4 ? M_KEY : M_COIN;
  if (bmp == kidSprite || bmp == kidSpriteSuck_plus_mask) return M_KID;
  if (bmp == balloon_plus_mask) return M_BALLOON;
  if (bmp == walkerSprite) return M_WALKER;
  if (bmp == fan || bmp == particle || bmp == testhfan) return M_FAN;
  if (bmp == sprSpikes) return M_SPIKES;
  if (bmp == door) return M_DOOR;
  if (bmp == badgeMysticBalloon || bmp == badgeNextLevel || bmp == badgeGameOver || bmp == badgeLevel || bmp == badgePause || bmp == badgePressKey || bmp == badgeElements || bmp == badgeHighScore || bmp == badgeBorder || bmp == badgeSuper || bmp == stars || bmp == madeBy) return M_BADGE;
  if (bmp == leftGuyLeftEye || bmp == leftGuyRightEye || bmp == rightGuyEyes) return M_FACES;
  if (bmp == elementsHUD || bmp == smallMask || bmp == numbersSmall || bmp == numbersBig || bmp == numbersBigMask || bmp == numbersBigMask01) return M_HUD;
  if (bmp == mainMenu || bmp == mainMenuTwo || bmp == continueMenu || bmp == jboxMenu || bmp == soundMenu || bmp == selector_plus_mask || bmp == jukeArrowL || bmp == jukeArrowR) return M_MENU;
  if (bmp == arduboyLetters) return M_LETTERS;
  if (bmp == T_arg) return M_TARG;
  return M_NONE;
}
#endif
