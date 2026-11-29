// Heltec T114: piezo beeper on PIN_BEEPER (variants/heltec_t114/configuration.h, header GPIO45).
// The pin is driven with a PWM square wave of the tone frequency (a piezo only reacts to a changing
// voltage), the other lead of the piezo goes to GND. Idle level is LOW, so the piezo carries no DC.
// Whole file is compiled for BOARD_HELTEC_T114 only.
#pragma once

#if defined(BOARD_HELTEC_T114)

void t114BeepTone(uint16_t freq_hz, uint16_t ms);   // blocking; freq_hz 0 = pause of ms
void t114BeepWake();                                // two pitches: played after a wake-up from deep sleep

#endif
