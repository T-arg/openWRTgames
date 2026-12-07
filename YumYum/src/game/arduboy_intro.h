#ifndef ARDUBOY_INTRO_H
#define ARDUBOY_INTRO_H

// OPENWRT intro, the small version (the ARDUBOY intro of the Arduboy version, other letters, no sound):
// the 7 letters slide in from the right one after the other. No letter state: the position of every letter is a
// function of ONE frame counter. Use it like this:
//
//     byte introFrame = 0;
//     loop():  if (introFrame < INTRO_FRAMES) arduboyIntro(introFrame++);  else { ... the game / the logo ... }

// Defaults for setFrameRate(60). For another frame rate define these BEFORE including this file (see the table below).
#ifndef INTRO_STEP
#define INTRO_STEP        15      // frames between two letters (15 x 16 ms = 240 ms)
#define INTRO_SLIDE       20      // frames a letter needs to slide in, it lands on its note
#define INTRO_SPEED       6       // pixels per frame while sliding (SLIDE x SPEED must be at least 120)
#define INTRO_TAIL        20      // frames the finished word stays
#endif
#define INTRO_FRAMES      (6 * INTRO_STEP + INTRO_SLIDE + INTRO_TAIL)   // frames until the intro is over (60 fps: 130)
//   fps  frame   STEP    SLIDE x SPEED    TAIL
//    60   16 ms   15      20 x 6           20
//    45   22 ms   11      15 x 8           15
//    30   33 ms    7      10 x 12          10

const unsigned char PROGMEM arduboyLetters[] =
{
  // width, height,
  8, 8,
  // FRAME 00 - 06 : O P E N W R T
  0x3e, 0x7f, 0x7f, 0x79, 0x79, 0x7f, 0x3e, 0x00, 0x7f, 0x7f, 0x7f, 0x19, 0x19, 0x1f, 0x0e, 0x00, 0x3e, 0x7f, 0x7f, 0x69, 0x69, 0x69, 0x61, 0x00, 0x7f, 0x7f, 0x7f, 0x0e, 0x1c, 0x7f, 0x7f, 0x00, 0x3f, 0x7f, 0x7f, 0x30, 0x78, 0x7f, 0x3f, 0x00, 0x7f, 0x7f, 0x7f, 0x0d, 0x0d, 0x7f, 0x76, 0x00, 0x03, 0x03, 0x7f, 0x7f, 0x7f, 0x03, 0x03, 0x00,
};

// draws frame f (0 .. INTRO_FRAMES - 1) of the intro
void arduboyIntro(byte f)
{
  for (byte i = 0; i < 7; i++)
  {
    if (f < INTRO_STEP * i) break;                              // this letter has not started yet
    byte d = f - INTRO_STEP * i;                                // frames since it started
    byte x = 36 + 8 * i;                                        // its place in the row
    if (d < INTRO_SLIDE + 2) x += (d < INTRO_SLIDE) ? INTRO_SPEED * (INTRO_SLIDE - d) - 2 : d - (INTRO_SLIDE + 2);   // slides in 2 px too far, then bounces back   // still sliding in from the right
    sprites.drawSelfMasked(x, 28, arduboyLetters, i);
  }
}

#endif
