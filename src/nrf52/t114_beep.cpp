// Heltec T114: piezo beeper. See t114_beep.h.

#if defined(BOARD_HELTEC_T114)

#include <Arduino.h>
#include "HardwarePWM.h"

#include "configuration.h"
#include "t114_beep.h"

#if defined(PIN_BEEPER)

#define BEEP_TOKEN   0x54424550u   // owner token of the PWM module ("TBEP")

void t114BeepTone(uint16_t freq_hz, uint16_t ms)
{
    if(freq_hz < 100 || freq_hz > 8000)   // a pause, or outside what the piezo plays
    {
        delay(ms);
        return;
    }

    if(!HwPWM2.takeOwnership(BEEP_TOKEN))   // module busy: stay silent, keep the timing
    {
        delay(ms);
        return;
    }

    const uint16_t top = (uint16_t)(1000000UL / freq_hz);   // 16 MHz / 16 = 1 MHz counter clock

    HwPWM2.setMaxValue(top);
    HwPWM2.setClockDiv(PWM_PRESCALER_PRESCALER_DIV_16);
    HwPWM2.addPin(PIN_BEEPER);
    HwPWM2.writePin(PIN_BEEPER, top / 2);   // 50 % duty: loudest

    delay(ms);

    HwPWM2.removePin(PIN_BEEPER);
    HwPWM2.stop();
    HwPWM2.releaseOwnership(BEEP_TOKEN);

    pinMode(PIN_BEEPER, OUTPUT);
    digitalWrite(PIN_BEEPER, LOW);          // idle low: no DC across the piezo
}

void t114BeepWake()
{
    t114BeepTone(2000, 150);   // low
    t114BeepTone(0, 50);
    t114BeepTone(3000, 150);   // high
}

#else

void t114BeepTone(uint16_t, uint16_t) {}
void t114BeepWake() {}

#endif

#endif
