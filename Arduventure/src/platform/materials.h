// ARDUVENTURE - materials for the ASCII and COLOR views (terminal edition)
// Every picture of the game gets a colour, a background and the characters that fill its solid parts.
// Included by term.cpp after the game, so the bitmaps are known here.
#ifndef MATERIALS_H
#define MATERIALS_H
struct Mat { uint8_t fg[3]; uint8_t bg[3]; uint8_t hasBg, region; const char *fill; };
static const Mat MATS[M_COUNT] = {
  /* NONE     */ { {235, 230, 215}, {190, 185, 165}, 1, 0, " " },   // the white world background (fillScreen) and the text boxes
  /* WORLD    */ { {140, 210, 110}, {30, 60, 25}, 1, 0, "#" },
  /* MAP      */ { {200, 180, 120}, {60, 50, 25}, 1, 0, "#" },
  /* MAPPLAYER*/ { {255, 80, 80}, {0, 0, 0}, 0, 0, "@" },
  /* PLAYER   */ { {255, 200, 120}, {100, 70, 30}, 1, 0, "@" },
  /* PEOPLE   */ { {130, 190, 255}, {30, 60, 110}, 1, 0, "&" },
  /* ENEMY    */ { {255, 100, 110}, {100, 25, 30}, 1, 0, "%" },
  /* BOSS     */ { {220, 120, 255}, {80, 30, 100}, 1, 0, "%" },
  /* SWORD    */ { {210, 220, 240}, {60, 65, 80}, 1, 0, "|" },
  /* TITLE    */ { {255, 210, 90}, {100, 70, 10}, 1, 0, "#" },
  /* FONT     */ { {255, 255, 255}, {0, 0, 0}, 0, 0, "#" },
};
static const uint8_t BACKGROUND[3] = { 10, 10, 14 };

uint8_t matOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == tileSheet || bmp == transitionSet) return M_WORLD;
  if (bmp == miniMapSheet) return M_MAP;
  if (bmp == miniMapPlayer) return M_MAPPLAYER;
  if (bmp == playerHead_plus_mask || bmp == playerFeet_plus_mask || bmp == playerDead || bmp == eyesBlinking) return M_PLAYER;
  if (bmp == peopleHead_plus_mask || bmp == npcBody_plus_mask || bmp == npcHead_plus_mask || bmp == npcHands_plus_mask) return M_PEOPLE;
  if (bmp == enemyHeads || bmp == enemyFeet) return M_ENEMY;
  if (bmp == bossSprites) return M_BOSS;
  if (bmp == titleSwordGrip || bmp == titleSwordGuard || bmp == titleSword) return M_SWORD;
  if (bmp == titleText || bmp == titleStartMask) return M_TITLE;
  if (bmp == font) return M_FONT;
  return M_NONE;
}
#endif
