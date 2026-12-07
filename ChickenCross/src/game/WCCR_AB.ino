/*
  Why Did the Chicken Cross the Street
  Arduboy version 0.0.1 - OpenWrt terminal edition (no sound)
  
  TEAM a.r.g.
  2026 - JO3RI

  Game License: MIT : https://opensource.org/licenses/MIT

*/

//determine the game
#define GAME_ID 39

#include "globals.h"
#include "menu.h"
#include "game.h"
#include "inputs.h"


typedef void (*FunctionPointer) ();
const FunctionPointer PROGMEM  mainGameLoop[] =
{
  stateMenuMain,
  stateMenuConf,
  stateMenuSdfx,
  stateMenuInfo,
  stateMenuPlay,
  stateMenuIntro,
  stateGamePlaying,
  stateGamePause,
  stateGameOver,
};


void setup()
{
  arduboy.boot();
  arduboy.setFrameRate(45);
  
};

void loop() {
  if (!(arduboy.nextFrame())) return;
  arduboy.pollButtons();
  arduboy.clear();
  ((FunctionPointer) pgm_read_word (&mainGameLoop[gameState]))();
  arduboy.display();
};

