#ifndef ATMLIB_H
#define ATMLIB_H
// Terminal build: no audio over SSH. The calls are kept so the game logic runs unchanged.
// ATM.check() still reports the title song's beat cue (2), so the title droids dance on the beat.
#include "Arduino.h"
#include "ATMcmds.h"
uint32_t term_millis();
struct ATMosc { uint8_t vol; uint16_t freq; };
static ATMosc osc[4];
class ATMsynth {
  bool playing, paused; uint8_t tempo; uint32_t lastBeat;
 public:
  void play(const uint8_t *) { playing = true; paused = false; tempo = 36; lastBeat = term_millis(); }
  void playSfx(const uint8_t *, uint8_t) {}
  void stop() { playing = false; }
  void pause() { paused = true; }
  void resume() { paused = false; }
  void playPause() { paused = !paused; }
  void setTempo(uint8_t t) { tempo = t; }
  void muteChannel(uint8_t) {}
  void unMuteChannel(uint8_t) {}
  uint8_t check() {
    if (!playing || paused || !tempo) return 0;
    uint32_t beat = 16000u / tempo, now = term_millis();      // ATM_CUE(2) once every 16 ticks
    if (now - lastBeat >= beat) { lastBeat += beat; if (now - lastBeat > beat) lastBeat = now; return 2; }
    return 0;
  }
};
#endif
