#ifndef MENU_H
#define MENU_H

#include <Arduino.h>
#include "globals.h"
byte hairFrame = 0;
byte eyesFrame = 0;
byte eyesSequence[] = {0, 1, 2, 3, 3, 3, 1};

void drawTitleScreen()
{
  byte eyesFrame2;
  if (arduboy.everyXFrames(10)) hairFrame++;
  if (arduboy.everyXFrames(2)) eyesFrame++;
  if (eyesFrame > 60)eyesFrame = 0;
  eyesFrame2 = eyesFrame;
  if (eyesFrame2 > 6) eyesFrame2 = 0;
  if (hairFrame > 3) hairFrame = 0;
  sprites.drawSelfMasked(36, 1, mermaidTitle, 0);
  sprites.drawSelfMasked(59, 21, mermaidTrident, 0);
  sprites.drawSelfMasked(62, 48, mermaidFin, 0);
  sprites.drawSelfMasked(4, 46, mermaidBody, 0);
  sprites.drawSelfMasked(3, 14, mermaidHair, hairFrame);
  sprites.drawSelfMasked(10, 24, mermaidBlink, eyesSequence[eyesFrame2]);
}

void stateMenuIntro()
{
  globalCounter++;
  if (globalCounter < 90) sprites.drawSelfMasked(36, 28, arduboyWord, 0);   // OPENWRT for 1.5 seconds, then the logo
  else sprites.drawSelfMasked(49, 20, T_arg, 0);
  if (globalCounter > 240)
  {
    globalCounter = 0;
    gameState = STATE_MENU_MAIN;
  }
}

void stateMenuMain()
{
  drawTitleScreen();
  for (byte i = 0; i < 2; i++)
  {
    sprites.drawSelfMasked(108, 40 +(i*8), menuText, i);               // terminal edition: PLAY INFO (no CONF and no JBOX: the game has no sound)
  }
  sprites.drawSelfMasked(92, 40 + 8*(menuSelection-2), trident, 0);
  if (arduboy.justPressed(DOWN_BUTTON) && (menuSelection < 3)) { menuSelection++; sfx(sfxMove, 1); }
  if (arduboy.justPressed(UP_BUTTON) && (menuSelection > 2)) { menuSelection--; sfx(sfxMove, 1); }
  if (arduboy.justPressed(B_BUTTON)) { gameState = menuSelection; sfx(sfxSelect, 1); }
}

void stateMenuInfo()
{
  sprites.drawSelfMasked(33, 10, mermaidTitle, 0);
  sprites.drawSelfMasked(36, 31, madeBy, 0);
  if (arduboy.justPressed(A_BUTTON | B_BUTTON)) gameState = STATE_MENU_MAIN;
}

void stateMenuSoundfx()                    // (gone in the terminal edition: the game has no sound)
{
  gameState = STATE_MENU_MAIN;
}

// JUKEBOX: UP/DOWN = MUSIC/SNDFX, LEFT = next number, RIGHT = previous number, B = play, A = stop (A again = back to the menu)
byte jbRow = 0;
byte jbNr[2];                                  // MUSIC 0..12, SNDFX 0..21

// little arrows left and right of the number (2 x 3 pixels, frame 0 points left, frame 1 right)
const unsigned char PROGMEM jbArrow[] = { 2, 8, 0x02, 0x07, 0x07, 0x02 };

void stateMenuJbox()                    // (gone in the terminal edition: the game has no sound)
{
  gameState = STATE_MENU_MAIN;
}

#endif
