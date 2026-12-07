#ifndef MENU_H
#define MENU_H

#include <Arduino.h>
#include "globals.h"

void stateMenuIntro()
{
  if (!arduboyIntro()) return;
  globalCounter++;
  sprites.drawSelfMasked(49, 20, T_arg, 0);
  drawTwinkles(49, 20, globalCounter);
  if (globalCounter > 180)
  {
    globalCounter = 0;
    for (byte i = 0; i < 16; i++)
    {
      titleBubbles[i].resetPos(false);
    }
    gameState = STATE_MENU_MAIN;
  }
};

// the main menu is a 2 x 2 grid:  PLAY JBOX / INFO CONF   (menuPos bit 0 = column, bit 1 = row)
const byte PROGMEM menuStates[] = { STATE_MENU_PLAY, STATE_MENU_JBOX, STATE_MENU_INFO, STATE_MENU_SOUNDFX };
const byte PROGMEM menuFrames[] = { 0, 3, 1, 2 };                 // PLAY JBOX INFO CONF in titleMenu_plus_mask

void stateMenuMain()
{
  for (byte i = 0; i < 4; i++) sprites.drawSelfMasked(32 * i, 0, titleScreen, i);
  // terminal edition: only PLAY and INFO, under each other (the game has no sound, so no JBOX and no CONF)
  menuPos &= 2;
  for (byte i = 0; i < 4; i += 2) sprites.drawPlusMask(86, 2 + 12 * (i >> 1), titleMenu_plus_mask, pgm_read_byte(&menuFrames[i]));
  sprites.drawPlusMask(86, 2 + 12 * (menuPos >> 1), bubbles_plus_mask, bubblesFrame);
  byte old = menuPos;
  if (arduboy.justPressed(DOWN_BUTTON | RIGHT_BUTTON)) menuPos = 2;
  if (arduboy.justPressed(UP_BUTTON | LEFT_BUTTON)) menuPos = 0;
  if (menuPos != old) sfx(SFX_MOVE);
  if (arduboy.justPressed(A_BUTTON | B_BUTTON))
  {
    gameState = pgm_read_byte(&menuStates[menuPos]);
    sfx(SFX_SELECT);
  }
}

void stateMenuHelp()
{
  if (arduboy.justPressed(A_BUTTON | B_BUTTON)) gameState = STATE_MENU_MAIN;
}

void stateMenuInfo()
{
  sprites.drawSelfMasked(14 , 8 , trollyFishTitle, 0);
  sprites.drawSelfMasked(26 , 30 , madeBy01, 0);
  sprites.drawSelfMasked(51 , 38 , madeBy02, 0);
  sprites.drawSelfMasked(30 , 50 , madeBy03, 0);
  drawWeed();
  drawBubbles(false);
  if (arduboy.justPressed(A_BUTTON | B_BUTTON)) gameState = STATE_MENU_MAIN;
}

// CONF (sound) is gone in the terminal edition: the game has no sound
void stateMenuSoundfx()
{
  gameState = STATE_MENU_MAIN;
}


void stateMenuPlay()
{
  musicPickGameTune();                         // a different tune every game
  gameState = STATE_GAME_INIT_LEVEL;
}

// the jukebox: MUSIC (UP) and SNDFX (DOWN), LEFT = next number, RIGHT = previous number, B = play, A = stop (and leave when nothing plays)
byte jbRow = 0;
byte jbNr[2];                                  // MUSIC 0..6, SNDFX 0..9

// little arrows left and right of the number (2 x 3 pixels, frame 0 points left, frame 1 right)
const unsigned char PROGMEM jbArrow[] = { 2, 8, 0x02, 0x07, 0x07, 0x02 };

void stateMenuJbox()                                  // (the jukebox is gone in the terminal edition)
{
  gameState = STATE_MENU_MAIN;
}


#endif
