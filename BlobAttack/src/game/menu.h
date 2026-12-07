#ifndef MENU_H
#define MENU_H

#include <Arduino.h>
#include "globals.h"

byte sequenceFrame;
const unsigned char PROGMEM frameSequences[] = {
  // bouncing Ball Frame Sequence
  0, 1, 2, 0, 0, 0, 0, 0,
  // bouncing Ball Height Sequence
  0, 0, 0, 1, 0, 0, 0, 0,
  // game title Height Sequence
  1, 2, 3, 4, 5, 4, 3, 2,
};

void drawTitleScreen()
{
  if (arduboy.everyXFrames(5)) sequenceFrame = (++sequenceFrame) % 8;
  drawRle(splashScreen, 0, 128);
}

void stateMenuIntro()
{
  globalCounter++;
  if (globalCounter < 130)                                       // the letters of OPENWRT slide in from the right, one after the other
  {
    for (byte i = 0; i < 7; i++)
    {
      int d = globalCounter - 17 * i;                            // frames since this letter started to move
      if (d < 0) break;
      int x = 36 + 8 * i;
      if (d < 20) x += 6 * (20 - d);
      sprites.drawSelfMasked(x, 28, arduboyLetters, i);
    }
  }
  else sprites.drawSelfMasked(49, 20, T_arg, 0);
  if (globalCounter > 254)
  {
    gameState = STATE_MENU_MAIN;
    globalCounter = 0;
  }
}

void stateMenuMain()
{
  drawTitleScreen();
  // terminal edition: only PLAY and INFO (the game has no sound, so no CONF and no JBOX), centred
  sprites.drawPlusMask(40 + (22 * (menuSelection - 3)), 52, selectorOne_plus_mask, 0);
  sprites.drawErase(42, 54, mainMenuTwo, 0);
  sprites.drawPlusMask(48 + (22 * (menuSelection - 3)), 44 - pgm_read_byte(&frameSequences[sequenceFrame + 8]), bouncingBall_plus_mask, pgm_read_byte(&frameSequences[sequenceFrame]));
  if (arduboy.justPressed(RIGHT_BUTTON) && (menuSelection < 4)) { menuSelection++; }
  if (arduboy.justPressed(LEFT_BUTTON) && (menuSelection > 3)) { menuSelection--; }
  if (arduboy.justPressed(A_BUTTON | B_BUTTON)) { gameState = menuSelection; }
}

void stateMenuHelp()
{
  if (arduboy.justPressed(A_BUTTON | B_BUTTON)) gameState = STATE_MENU_MAIN;
}


void stateMenuInfo()
{
  if (arduboy.everyXFrames(5)) sequenceFrame = (++sequenceFrame) % 8;
  sprites.drawSelfMasked(19, 27, madeBy, 0);
  sprites.drawSelfMasked(5, pgm_read_byte(&frameSequences[sequenceFrame + 16]), gameTitle, 0);
  if (arduboy.justPressed(A_BUTTON | B_BUTTON)) gameState = STATE_MENU_MAIN;
}

// CONF (sound) and the jukebox are gone in the terminal edition: the game has no sound
void stateMenuSoundfx()
{
  gameState = STATE_MENU_MAIN;
}

void stateMenuJbox()
{
  gameState = STATE_MENU_MAIN;
}

#endif
