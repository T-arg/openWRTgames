#ifndef MENU_H
#define MENU_H

#define SET_THE_DANCERS_Y       ROOM_DRAWING_OFFSET + 9

#include "globals.h"
#include "room.h"

// the OPENWRT intro at 45 fps (see the table in arduboy_intro.h)
#define INTRO_STEP        11
#define INTRO_TICKS       6
#define INTRO_SLIDE       15
#define INTRO_SPEED       8
#define INTRO_TAIL        15
#include "arduboy_intro.h"

// main ticker: "         CONF   INFO PLAY"  (OpenWrt edition: no SDFX, there is no sound)
// each glyph is 4 columns; the words start at char 9, 16 and 21
PROGMEM const byte menuWordX[] = { 36, 64, 84 };
PROGMEM const byte menuWordState[] = { STATE_MENU_CONF, STATE_MENU_INFO, STATE_MENU_PLAY };

void drawTitleScreen()
{
  if (currentRoomY == 0) currentRoomY = ROOM_DRAWING_OFFSET;
  drawWalls();
}

void checkSoundState(byte mode)
{
  soundMode = mode;
  if (mode == 3)
  {
    ATM.stop();
    arduboy.audio.off();
    return;
  }
  arduboy.audio.on();
  ATM.play(titleSong);
  if (mode >= 2) ATM.pause();   // SFX only: keep ISR, freeze score
}

byte tickerYAt(byte x)
{
  return (x < 58) ? (x >> 1) : (58 - (x >> 1));
}

void drawSelectedWordMask(byte x0)
{
  if (arduboy.everyXFrames(16)) bitToggle(showMask, 0);
  if (!showMask) return;
  for (byte i = 0; i < 8; i++)
  {
    byte x = x0 + (i << 1);
    sprites.drawPlusMask(x, currentRoomY + 38 - tickerYAt(x), selector_plus_mask, 0);
  }
}

void statePrepForMainMenu()
{
  currentRoomY = ROOM_DRAWING_OFFSET;
  loadAndFillMessage(0);
  setTicker = TEXT_STAND_STILL;
  showTicker = TRUE;
  gameState = STATE_MENU_MAIN;
}

void stateMenuIntro()
{
  if (introFrame < INTRO_FRAMES) arduboyIntro(introFrame);   // the OPENWRT letters land on the notes ...
  else
  {
    if (introFrame == INTRO_FRAMES) playMenuMusic();         // ... the title song starts with the T-arg logo
    sprites.drawSelfMasked(49, 20, T_arg, 0);
    if (introFrame > INTRO_FRAMES + 52) statePrepForMainMenu();
  }
  introFrame++;
}

void stateMenuMain()
{
  drawTitleScreen();
  drawFloor();

  drawSelectedWordMask(pgm_read_byte(&menuWordX[menuSelection]));

  if (ATM.check()== 2) danceDroid = !danceDroid;

  drawFlip(51, 9+SET_THE_DANCERS_Y, droid_plus_mask, 2+danceDroid);

  // drawing the 4 enemies on the title screen a loop is not saving memory
  drawFlip(75, 21+SET_THE_DANCERS_Y, enemies_plus_mask, 2+danceDroid);
  drawFlip(27, 21+SET_THE_DANCERS_Y, enemies_plus_mask, 6+danceDroid);
  drawFlip(99, 33+SET_THE_DANCERS_Y, enemies_plus_mask, 10+danceDroid);
  drawFlip(3, 33+SET_THE_DANCERS_Y, enemies_plus_mask, 14+danceDroid);



  if (arduboy.justPressed(RIGHT_BUTTON) && (menuSelection < 2))
  {
    play_SFX(SFX_MENU);
    menuSelection++;
  }
  if (arduboy.justPressed(LEFT_BUTTON) && (menuSelection > 0))
  {
    play_SFX(SFX_MENU);
    menuSelection--;
  }
  if (arduboy.justPressed(A_BUTTON | B_BUTTON))
  {
    play_SFX(SFX_PICKUP);
    gameState = pgm_read_byte(&menuWordState[menuSelection]);
    loadAndFillMessage(gameState);
    
  }
}

void stateMenuConf()
{
  drawTitleScreen();
  drawFloor();
  // " BUTTON SCHEME    N<>S  E<>W"  N<>S @ char 18 → x72, E<>W @ char 24 → x96
  drawSelectedWordMask(buttonSchemeOffset ? 96 : 72);
  if (arduboy.justPressed(RIGHT_BUTTON))
  {
    play_SFX(SFX_MENU);
    buttonSchemeOffset = 4;
  }
  if (arduboy.justPressed(LEFT_BUTTON))
  {
    play_SFX(SFX_MENU);
    buttonSchemeOffset = 0;
  }
  if (arduboy.justPressed(A_BUTTON | B_BUTTON))
  {
    play_SFX(SFX_PICKUP);
    statePrepForMainMenu();
  }
}

void stateMenuInfo()
{
  drawTitleScreen();
  drawFloor();
  setTicker = TEXT_SCROLL_LEFT;
  if (arduboy.justPressed(A_BUTTON | B_BUTTON))
  {
    play_SFX(SFX_PICKUP);
    statePrepForMainMenu();
  }
}

void stateMenuSdfx()                             // OpenWrt edition: no sound, nothing leads here
{
  statePrepForMainMenu();
}

#endif
