#pragma once

// Candidate pins only: verify continuity and connected peripherals on the actual board.
// The ST7789 application enables STEP/DIR for the user's wired motor test.
// This does not control driver ENABLE or constitute a hardware safety interlock.
#ifndef BOARD_WIRING_VERIFIED
#define BOARD_WIRING_VERIFIED 0
#endif
namespace BoardPins {
constexpr int Step = 27;  // CN1, on common single-USB resistive CYD
constexpr int Dir = 22;   // P3, possibly also CN1
constexpr int Backlight = 21;
constexpr int TouchCs = 33;
constexpr int TouchClock = 25;
constexpr int TouchMiso = 39;
constexpr int TouchMosi = 32;
constexpr int TouchIrq = 36;
// GPIO21 is backlight on common boards, not a free P3 pin on every revision.
}
