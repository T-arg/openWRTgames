// SIRENE - materials for the ASCII and COLOR views (terminal edition)
// Every picture of the game gets a colour, a background and the characters that fill its solid parts.
// Included by term.cpp after the game, so the bitmaps are known here.
#ifndef MATERIALS_H
#define MATERIALS_H
struct Mat { uint8_t fg[3]; uint8_t bg[3]; uint8_t hasBg, region; const char *fill; };
static const Mat MATS[M_COUNT] = {
  /* NONE     */ { {240, 240, 235}, {0, 0, 0},      0, 0, "#" },
  /* MERMAID  */ { {120, 240, 200}, {20, 80, 70}, 1, 0, "@" },
  /* HAIR     */ { {255, 120, 90}, {100, 35, 20}, 1, 0, "%" },
  /* FACE     */ { {255, 215, 190}, {0, 0, 0}, 0, 0, "#" },
  /* TRIDENT  */ { {255, 215, 80}, {0, 0, 0}, 0, 0, "#" },
  /* TITLE    */ { {170, 220, 255}, {25, 60, 110}, 1, 0, "#" },
  /* MAGIC    */ { {190, 170, 255}, {0, 0, 0}, 0, 0, "*" },
  /* BUBBLE   */ { {190, 235, 255}, {0, 0, 0}, 0, 0, "o" },
  /* FISH     */ { {255, 150, 70}, {100, 50, 15}, 1, 0, "%" },
  /* JELLY    */ { {240, 130, 255}, {90, 30, 100}, 1, 0, "&" },
  /* OCTOPUS  */ { {255, 90, 110}, {100, 25, 35}, 1, 0, "&" },
  /* SHOT     */ { {255, 240, 120}, {0, 0, 0}, 0, 0, "*" },
  /* SHARK    */ { {150, 170, 200}, {45, 55, 75}, 1, 0, "#" },
  /* SEAHORSE */ { {255, 200, 90}, {100, 70, 10}, 1, 0, "$" },
  /* SHIP     */ { {210, 150, 90}, {80, 50, 20}, 1, 0, "=" },
  /* SAIL     */ { {240, 235, 220}, {90, 85, 75}, 1, 0, "#" },
  /* SUN      */ { {255, 240, 150}, {0, 0, 0}, 0, 0, "|" },
  /* COLUMN   */ { {170, 180, 210}, {50, 55, 75}, 1, 0, "#" },
  /* POWERUP  */ { {120, 255, 180}, {20, 90, 50}, 1, 0, "#" },
  /* HUD      */ { {255, 255, 255}, {0, 0, 0}, 0, 0, "#" },
  /* TEXT     */ { {255, 220, 120}, {0, 0, 0}, 0, 0, "#" },
  /* MENU     */ { {220, 240, 255}, {0, 0, 0}, 0, 0, "#" },
  /* LETTERS  */ { {255, 255, 255}, {0, 0, 0}, 0, 0, "#" },
  /* TARG     */ { {254, 250, 235}, {0, 0, 0}, 0, 0, "#" },
};
static const uint8_t BACKGROUND[3] = { 5, 16, 38 };

uint8_t matOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == mermaid_plus_mask || bmp == mermaidBody || bmp == mermaidFin) return M_MERMAID;
  if (bmp == mermaidHair) return M_HAIR;
  if (bmp == mermaidBlink) return M_FACE;
  if (bmp == mermaidTrident || bmp == trident) return M_TRIDENT;
  if (bmp == mermaidTitle || bmp == madeBy) return M_TITLE;
  if (bmp == magic || bmp == chargeSparkles || bmp == chargeBar_plus_mask || bmp == protectionShield || bmp == shieldX || bmp == shieldY) return M_MAGIC;
  if (bmp == bubbles || bmp == puff) return M_BUBBLE;
  if (bmp == enemyFishy_plus_mask || bmp == enemyFish_plus_mask) return M_FISH;
  if (bmp == enemyJellyfish_plus_mask) return M_JELLY;
  if (bmp == enemyOctopus_plus_mask) return M_OCTOPUS;
  if (bmp == enemyBullets) return M_SHOT;
  if (bmp == Shark) return M_SHARK;
  if (bmp == seahorse || bmp == seahorseFin || bmp == seahorseTiny) return M_SEAHORSE;
  if (bmp == pirateshipBowsprit || bmp == pirateshipCrowsnest || bmp == pirateshipYardarm || bmp == pirateshipHull) return M_SHIP;
  if (bmp == pirateshipSail || bmp == pirateSkull) return M_SAIL;
  if (bmp == sunRay) return M_SUN;
  if (bmp == columnSmall_plus_mask || bmp == columnBig_plus_mask || bmp == seaShell) return M_COLUMN;
  if (bmp == hearts) return M_OCTOPUS;
  if (bmp == powerUP_plus_mask) return M_POWERUP;
  if (bmp == numbersSmall || bmp == numbersBig || bmp == bossLife_plus_mask) return M_HUD;
  if (bmp == textGame || bmp == textOver || bmp == textHighscore || bmp == textScore || bmp == textStage || bmp == textPause || bmp == textTheEnd) return M_TEXT;
  if (bmp == menuText || bmp == jboxText || bmp == jbArrow) return M_MENU;
  if (bmp == arduboyWord) return M_LETTERS;
  if (bmp == T_arg) return M_TARG;
  return M_NONE;
}
#endif
