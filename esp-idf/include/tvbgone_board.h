/**
 * tvbgone_board.h — TV-B-Gone kit V2 r2 board support.
 *
 * An ESP32-C3 SuperMini on the kit's PCB: four IR LEDs switched by a MOSFET
 * on CONFIG_TVBGONE_IR_LED_GPIO, a TSOP38238 IR receiver on
 * CONFIG_TVBGONE_IR_RX_GPIO, and two buttons to ground (S1, and S2 on the C3's
 * BOOT strap pin). This straddle only parks those pins; nothing here drives the
 * LEDs or reads the receiver or buttons.
 */
#pragma once

#include "sdkconfig.h"
#include "service.h"

#define BOARD_NAME  "TV-B-Gone V2r2"

/* The IR LED driver's off level. The LEDs run at amperes through 1 ohm and are
 * rated for short pulses only, so this is the level the pin sits at whenever
 * nothing is sending. */
#if CONFIG_TVBGONE_IR_LED_ACTIVE_HIGH
#define TVBGONE_IR_LED_OFF  0
#else
#define TVBGONE_IR_LED_OFF  1
#endif

/**
 * Board bring-up, as a registered Service. onStart runs on bare hardware before
 * spangapInit(): it drives the IR LED pin to its off level (detect_hw() already
 * has, before any onStart) and sets the receiver and buttons up as inputs.
 * onInit publishes sys.board once storage exists.
 */
class TvbGoneBoard : public Service {
public:
    void onStart() override;
    void onInit()  override;
};
