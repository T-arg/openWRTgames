#ifndef MENU_H
#define MENU_H


#include "globals.h"
#include "title.h"

void stateMenuIntro()
{
  if (introFrame < INTRO_FRAMES) arduboyIntro(introFrame);   // the OPENWRT letters slide in ...
  else
  {
    sprites.drawSelfMasked(49, 20, T_arg, 0);                // ... then the small T-arg logo
    if (introFrame > INTRO_FRAMES + 52) gameState = STATE_MENU_MAIN;
  }
  introFrame++;
}

void stateMenuMain()
{
  drawTitle();                                  // the moving playfield, the logo and the menu (title.h)

  if (arduboy.justPressed(RIGHT_BUTTON) && (menuSelection < 1)) menuSelection++;
  if (arduboy.justPressed(LEFT_BUTTON) && (menuSelection > 0)) menuSelection--;
  if (arduboy.justPressed(A_BUTTON | B_BUTTON))
  {
    if (menuSelection == 0) gameState = STATE_MENU_INFO;           // INFO
    else                                                           // PLAY
    {
      titleReady = false;                       // the title builds a new world next time
      newGame = true;
      gameState = STATE_GAME_PLAYING;
    }
  }
}

// INFO (CREATED BY JO3RI): A / B goes back to the title
void stateMenuConf()                              // (no sound in this version, so no CONF: nothing leads here)
{
  gameState = STATE_MENU_MAIN;
}

void stateMenuInfo()
{
  drawInfo();
  if (arduboy.justPressed(A_BUTTON | B_BUTTON)) gameState = STATE_MENU_MAIN;
}

void stateMenuSdfx()                              // (the jukebox is gone: nothing leads here any more)
{
  gameState = STATE_MENU_MAIN;
}

#endif
