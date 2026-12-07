#ifndef ATMCMDS_H
#define ATMCMDS_H
// Terminal build: song data is kept as bytes but never played.
#include <stdint.h>
#define ATM_NOTE_C1 1
#define ATM_NOTE_C1_ 2
#define ATM_NOTE_D1 3
#define ATM_NOTE_D1_ 4
#define ATM_NOTE_E1 5
#define ATM_NOTE_E1_ 6
#define ATM_NOTE_F1 7
#define ATM_NOTE_F1_ 8
#define ATM_NOTE_G1 9
#define ATM_NOTE_G1_ 10
#define ATM_NOTE_A1 11
#define ATM_NOTE_A1_ 12
#define ATM_NOTE_B1 13
#define ATM_NOTE_B1_ 14
#define ATM_NOTE_C2 15
#define ATM_NOTE_C2_ 16
#define ATM_NOTE_D2 17
#define ATM_NOTE_D2_ 18
#define ATM_NOTE_E2 19
#define ATM_NOTE_E2_ 20
#define ATM_NOTE_F2 21
#define ATM_NOTE_F2_ 22
#define ATM_NOTE_G2 23
#define ATM_NOTE_G2_ 24
#define ATM_NOTE_A2 25
#define ATM_NOTE_A2_ 26
#define ATM_NOTE_B2 27
#define ATM_NOTE_B2_ 28
#define ATM_NOTE_C3 29
#define ATM_NOTE_C3_ 30
#define ATM_NOTE_D3 31
#define ATM_NOTE_D3_ 32
#define ATM_NOTE_E3 33
#define ATM_NOTE_E3_ 34
#define ATM_NOTE_F3 35
#define ATM_NOTE_F3_ 36
#define ATM_NOTE_G3 37
#define ATM_NOTE_G3_ 38
#define ATM_NOTE_A3 39
#define ATM_NOTE_A3_ 40
#define ATM_NOTE_B3 41
#define ATM_NOTE_B3_ 42
#define ATM_NOTE_C4 43
#define ATM_NOTE_C4_ 44
#define ATM_NOTE_D4 45
#define ATM_NOTE_D4_ 46
#define ATM_NOTE_E4 47
#define ATM_NOTE_E4_ 48
#define ATM_NOTE_F4 49
#define ATM_NOTE_F4_ 50
#define ATM_NOTE_G4 51
#define ATM_NOTE_G4_ 52
#define ATM_NOTE_A4 53
#define ATM_NOTE_A4_ 54
#define ATM_NOTE_B4 55
#define ATM_NOTE_B4_ 56
#define ATM_NOTE_C5 57
#define ATM_NOTE_C5_ 58
#define ATM_NOTE_D5 59
#define ATM_NOTE_D5_ 60
#define ATM_NOTE_E5 61
#define ATM_NOTE_E5_ 62
#define ATM_NOTE_F5 63
#define ATM_NOTE_F5_ 1
#define ATM_NOTE_G5 2
#define ATM_NOTE_G5_ 3
#define ATM_NOTE_A5 4
#define ATM_NOTE_A5_ 5
#define ATM_NOTE_B5 6
#define ATM_NOTE_B5_ 7
#define ATM_NOTE_C6 8
#define ATM_NOTE_C6_ 9
#define ATM_NOTE_D6 10
#define ATM_NOTE_D6_ 11
#define ATM_NOTE_E6 12
#define ATM_NOTE_E6_ 13
#define ATM_NOTE_F6 14
#define ATM_NOTE_F6_ 15
#define ATM_NOTE_G6 16
#define ATM_NOTE_G6_ 17
#define ATM_NOTE_A6 18
#define ATM_NOTE_A6_ 19
#define ATM_NOTE_B6 20
#define ATM_NOTE_B6_ 21
#define ATM_NOTE_C7 22
#define ATM_NOTE_C7_ 23
#define ATM_NOTE_D7 24
#define ATM_NOTE_D7_ 25
#define ATM_NOTE_E7 26
#define ATM_NOTE_E7_ 27
#define ATM_NOTE_F7 28
#define ATM_NOTE_F7_ 29
#define ATM_NOTE_G7 30
#define ATM_NOTE_G7_ 31
#define ATM_NOTE_A7 32
#define ATM_NOTE_A7_ 33
#define ATM_NOTE_B7 34
#define ATM_NOTE_B7_ 35
#define ATM_NOTE_C8 36
#define ATM_NOTE_C8_ 37
#define ATM_NOTE_D8 38
#define ATM_NOTE_D8_ 39
#define ATM_NOTE_E8 40
#define ATM_NOTE_E8_ 41
#define ATM_NOTE_F8 42
#define ATM_NOTE_F8_ 43
#define ATM_NOTE_G8 44
#define ATM_NOTE_G8_ 45
#define ATM_NOTE_A8 46
#define ATM_NOTE_A8_ 47
#define ATM_NOTE_B8 48
#define ATM_NOTE_B8_ 49
#define ATM_RETURN 0xE0
#define ATM_STOP_CHAN 0xE0
#define ATM_ARP_OFF 0xE0
#define ATM_VIB_OFF 0xE0
#define ATM_TREM_OFF 0xE0
#define ATM_TRA_OFF 0xE0
#define ATM_SL_VOL_OFF 0xE0
#define ATM_SL_FRQ_OFF 0xE0
#define ATM_NOISE_OFF 0xE0
#define ATM_GLIS_OFF 0xE0
#define ATM_CUT_OFF 0xE0
#define ATM_NOTE_OFF 0xE0
#define ATM_DELAY(a) 0xE1, (uint8_t)(a)
#define ATM_GOTO(a) 0xE1, (uint8_t)(a)
#define ATM_VOL(a) 0xE1, (uint8_t)(a)
#define ATM_SET_TRA(a) 0xE1, (uint8_t)(a)
#define ATM_SL_VOL(a) 0xE1, (uint8_t)(a)
#define ATM_ADD_TRA(a) 0xE1, (uint8_t)(a)
#define ATM_GLIS(a) 0xE1, (uint8_t)(a)
#define ATM_SET_TEMPO(a) 0xE1, (uint8_t)(a)
#define ATM_CUE(a) 0xE1, (uint8_t)(a)
#define ATM_CUT(a) 0xE1, (uint8_t)(a)
#define ATM_NOISE(a) 0xE1, (uint8_t)(a)
#define ATM_SL_FRQ(a) 0xE1, (uint8_t)(a)
#define ATM_ADD_TEMPO(a) 0xE1, (uint8_t)(a)
#define ATM_SL_VOL_ADV(a) 0xE1, (uint8_t)(a)
#define ATM_SL_FRQ_ADV(a) 0xE1, (uint8_t)(a)
#define ATM_GOTO_ADV(a) 0xE1, (uint8_t)(a)
#define ATM_TREM_ONE(a) 0xE1, (uint8_t)(a)
#define ATM_REPEAT(a,b) 0xE2, (uint8_t)(a), (uint8_t)(b)
#define ATM_ARP(a,b) 0xE2, (uint8_t)(a), (uint8_t)(b)
#define ATM_VIB(a,b) 0xE2, (uint8_t)(a), (uint8_t)(b)
#define ATM_TREM(a,b) 0xE2, (uint8_t)(a), (uint8_t)(b)
#define ATM_SFX_TRACK(name, ...) const uint8_t name[] = { __VA_ARGS__ }
#endif
