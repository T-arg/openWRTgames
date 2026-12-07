// TROLLY FISH - materials for the ASCII and COLOR views (terminal edition)
// Every picture of the game gets a colour, a background and the characters that fill its solid parts.
// Included by term.cpp after the game, so the bitmaps are known here.
#ifndef MATERIALS_H
#define MATERIALS_H
struct Mat { uint8_t fg[3]; uint8_t bg[3]; uint8_t hasBg, region; const char *fill; };
static const Mat MATS[M_COUNT] = {
  /* NONE     */ { {240, 240, 235}, {0, 0, 0},      0, 0, "#" },
  /* TITLE    */ { {120, 200, 255}, {15, 50, 100}, 1, 0, "#" },
  /* TROLLY   */ { {255, 170, 60}, {110, 60, 10}, 1, 0, "@" },
  /* BADFISH  */ { {255, 90, 90}, {100, 25, 25}, 1, 0, "%" },
  /* JELLY    */ { {240, 130, 255}, {90, 30, 100}, 1, 0, "&" },
  /* EEL      */ { {130, 230, 120}, {30, 80, 30}, 1, 0, "=" },
  /* BUBBLE   */ { {190, 235, 255}, {0, 0, 0}, 0, 0, "o" },
  /* SHOCK    */ { {255, 255, 140}, {0, 0, 0}, 0, 0, "*" },
  /* STAR     */ { {255, 200, 90}, {100, 70, 10}, 1, 0, "*" },
  /* POWERUP  */ { {120, 255, 200}, {20, 90, 60}, 1, 0, "#" },
  /* WEED     */ { {80, 200, 110}, {0, 0, 0}, 0, 0, "}" },
  /* HUD      */ { {255, 255, 255}, {0, 0, 0}, 0, 0, "#" },
  /* TEXT     */ { {255, 230, 120}, {90, 70, 10}, 1, 0, "#" },
  /* MENU     */ { {255, 230, 140}, {0, 0, 0}, 0, 0, "#" },
  /* LETTERS  */ { {255, 255, 255}, {0, 0, 0}, 0, 0, "#" },
  /* TARG     */ { {254, 250, 235}, {0, 0, 0}, 0, 0, "#" },
};
static const uint8_t BACKGROUND[3] = { 6, 18, 42 };

uint8_t matOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == titleScreen || bmp == trollyFishTitle) return M_TITLE;
  if (bmp == Trolly_plus_mask) return M_TROLLY;
  if (bmp == badFishy_plus_mask) return M_BADFISH;
  if (bmp == jellyFish_plus_mask) return M_JELLY;
  if (bmp == eel_plus_mask) return M_EEL;
  if (bmp == bubbles_plus_mask || bmp == smallBubbles_plus_mask || bmp == bigBubble_plus_mask || bmp == bubbleBullet_plus_mask) return M_BUBBLE;
  if (bmp == shockAura) return M_SHOCK;
  if (bmp == starFish_plus_mask) return M_STAR;
  if (bmp == powerUps_plus_mask) return M_POWERUP;
  if (bmp == seaWeedSmall || bmp == seaWeedBig) return M_WEED;
  if (bmp == numbersSmall_plus_mask || bmp == numbersBig || bmp == hudAssets_plus_mask || bmp == bonusPoints_plus_mask) return M_HUD;
  if (bmp == gameOver || bmp == pause || bmp == madeBy01 || bmp == madeBy02 || bmp == madeBy03) return M_TEXT;
  if (bmp == titleMenu_plus_mask || bmp == jboxWords || bmp == soundMenu_plus_mask || bmp == jbArrow) return M_MENU;
  if (bmp == arduboyLetters) return M_LETTERS;
  if (bmp == T_arg) return M_TARG;
  return M_NONE;
}
#endif
