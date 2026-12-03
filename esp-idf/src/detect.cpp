/**
 * detect.cpp — is the hardware under this firmware a TV-B-Gone kit V2 r2?
 *
 * The board's one self-assertion: its own name on any C3 with 4 MB flash (the
 * IR receiver probe is disabled). See hw-lilygo-tdeck/esp-idf/src/detect.cpp for the
 * contract both callers hold it to, and detect_probe.h for why flashmon's
 * detector carries a hand-kept copy (as `detect_hw_tvbgone_v2r2`).
 *
 * The IR LED driver is parked off FIRST, before anything else is read. The LEDs
 * run at amperes through 1 ohm resistors and survive only short pulses, and the
 * MOSFET gate on that pin has nothing but a 47 kOhm pull-down holding it off, so
 * whatever the pad does before firmware drives it is current through the LEDs.
 * It stays driven whatever the answer: on a bare SuperMini, or any other C3
 * board this image could land on, an output at that level drives nothing.
 */
#include "detect_probe.h"
#include "tvbgone_board.h"

#define DETECT_IR_LED   CONFIG_TVBGONE_IR_LED_GPIO
#define DETECT_IR_RX    CONFIG_TVBGONE_IR_RX_GPIO

extern "C" const char* detect_hw(void)
{
    detect_pin_hold(DETECT_IR_LED, TVBGONE_IR_LED_OFF);

    if (!detect_flash_mb(4)) return NULL;

    /* IR receiver check is disabled until the receiver is powered from 3.3 V.
    if (detect_pin_idle(DETECT_IR_RX, 1, 12, 1000) == 0) {
        detect_miss("IR receiver line never high on GPIO%d — not a TV-B-Gone V2r2",
                    DETECT_IR_RX);
        return NULL;
    }
    */

    detect_found("hw_tvbgone_v2r2");
    return "hw-tvbgone-v2r2";
}
