#pragma once
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <cstdint>
#define OUTPUT 1
#define LOW 0
#define HIGH 1
using boolean = bool;
template <typename T> inline T max(T a, T b) { return a > b ? a : b; }
template <typename T> inline T constrain(T value, T low, T high) {
    return value < low ? low : value > high ? high : value;
}
inline int outputCount = 0;
inline int writeCount = 0;
inline int highWriteCount = 0;
struct PinEvent { bool mode; int pin; int value; };
inline PinEvent pinEvents[256]{};
inline int pinEventCount = 0;
inline unsigned long mockMicros = 0;
inline void pinMode(int pin, int mode) {
    ++outputCount;
    if (pinEventCount < 256) pinEvents[pinEventCount++] = {true, pin, mode};
}
inline void digitalWrite(int pin, int level) {
    ++writeCount;
    if (level != LOW) ++highWriteCount;
    if (pinEventCount < 256) pinEvents[pinEventCount++] = {false, pin, level};
}
inline unsigned long micros() { return mockMicros; }
inline void delayMicroseconds(unsigned int duration) { mockMicros += duration; }
inline void yield() {}
struct MockSerial {
    template <typename... Args> void printf(const char*, Args...) {}
    void println(const char*) {}
};
inline MockSerial Serial;
