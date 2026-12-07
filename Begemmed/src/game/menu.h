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
    gameState = STATE_MENU_MAIN;
  }
}

void stateMenuMain()
{
  for (byte i = 0; i < 4; i++) sprites.drawSelfMasked(32 * i, 0, splashScreen, i);
  // terminal edition: only PLAY and INFO (the game has no sound, so no JBOX and no CONF)
  sprites.drawSelfMasked(0, 48, mainMenuTwo, menuSelection - STATE_MENU_PLAY);
  sprites.drawSelfMasked(64, 48, mainMenuTwo, menuSelection - STATE_MENU_PLAY + 2);
  if (arduboy.justPressed(RIGHT_BUTTON) && (menuSelection < STATE_MENU_INFO)) { menuSelection++; sfx(sfxMove); }
  if (arduboy.justPressed(LEFT_BUTTON) && (menuSelection > STATE_MENU_PLAY)) { menuSelection--; sfx(sfxMove); }
  if (arduboy.justPressed(A_BUTTON | B_BUTTON)) { gameState = menuSelection; sfx(sfxSelect); }
}

void stateMenuHelp()
{
  if (arduboy.justPressed(A_BUTTON | B_BUTTON)) gameState = STATE_MENU_MAIN;
}


void stateMenuInfo()
{
  sprites.drawSelfMasked(33, 16, title, 0);
  sprites.drawSelfMasked(37, 32, madeBy, 0);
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
