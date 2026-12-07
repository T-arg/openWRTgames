#ifndef ARDUINO_H
#define ARDUINO_H
// Terminal build of Escaper Droid: the bits of the Arduino core the game uses.
#include <stdint.h>
#include <stddef.h>
typedef uint8_t byte;
typedef bool boolean;
typedef uint16_t word;
#define PROGMEM
#define pgm_read_byte(a) (*(const uint8_t *)(a))
#define pgm_read_word(a) (*(a))
#define bitRead(v, b)   (((v) >> (b)) & 1)
#define bitSet(v, b)    ((v) |= (1UL << (b)))
#define bitClear(v, b)  ((v) &= ~(1UL << (b)))
#define bitToggle(v, b) ((v) ^= (1UL << (b)))
#define bit(b)          (1UL << (b))
#define _BV(b)          (1 << (b))
#include "binary.h"
#ifndef max
#define max(a, b) ((a) > (b) ? (a) : (b))
#define min(a, b) ((a) < (b) ? (a) : (b))
#endif
#undef abs
uint32_t micros();
uint32_t millis();
void delay(uint32_t ms);
#define abs(x) ((x) > 0 ? (x) : -(x))
// Arduino random(): a small xorshift generator
static uint32_t arduinoRandState = 2463534242u;
static inline void randomSeed(uint32_t s) { arduinoRandState = s ? s : 2463534242u; }
static inline uint32_t arduinoRandNext() { uint32_t x = arduinoRandState; x ^= x << 13; x ^= x >> 17; x ^= x << 5; return arduinoRandState = x; }
static inline long random(long hi) { return hi > 0 ? (long)(arduinoRandNext() % (uint32_t)hi) : 0; }
static inline long random(long lo, long hi) { return hi > lo ? lo + random(hi - lo) : lo; }
#if __STDC_HOSTED__
#include <string.h>
#else
extern "C" {
void *memset(void *d, int c, size_t n);
void *memcpy(void *d, const void *s, size_t n);
}
static inline size_t strlen(const char *s) { size_t n = 0; while (s[n]) n++; return n; }
#endif
#define constrain(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
#define memcpy_P memcpy
#define strcpy_P strcpy
#define pgm_read_dword(a) (*(const uint32_t *)(a))
#define pgm_read_ptr(a) (*(a))
static inline char *itoa(int v, char *buf, int base);
// the serial port: nothing to send it to
struct SerialStub {
  void begin(long) {}
  template <typename T> void print(T) {}
  template <typename T> void print(T, int) {}
  template <typename T> void println(T) {}
  void println() {}
  operator bool() { return false; }
};
static SerialStub Serial;
// avr-libc ltoa(): a number as text in the given base
static inline char *ltoa(long v, char *buf, int base) {
  char t[34]; int i = 0; bool neg = v < 0 && base == 10; unsigned long u = neg ? -(unsigned long)v : (unsigned long)v;
  do { int d = u % base; t[i++] = d < 10 ? '0' + d : 'a' + d - 10; u /= base; } while (u);
  int k = 0; if (neg) buf[k++] = '-'; while (i) buf[k++] = t[--i]; buf[k] = 0; return buf;
}
static inline char *itoa(int v, char *buf, int base) { return ltoa(v, buf, base); }
static inline char *utoa(unsigned v, char *buf, int base) { return ltoa((long)v, buf, base); }
#endif
