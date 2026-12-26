#pragma once
#include <cstdio>
#define OUTPUT 1
#define LOW 0
inline int outputCount = 0;
inline int writeCount = 0;
inline int highWriteCount = 0;
inline void pinMode(int, int) { ++outputCount; }
inline void digitalWrite(int, int level) { ++writeCount; if (level != LOW) ++highWriteCount; }
struct MockSerial {
    template <typename... Args> void printf(const char*, Args...) {}
    void println(const char*) {}
};
inline MockSerial Serial;
