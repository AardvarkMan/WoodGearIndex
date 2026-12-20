#pragma once
#include <cstdio>
#define OUTPUT 1
#define LOW 0
inline void pinMode(int, int) {}
inline void digitalWrite(int, int) {}
struct MockSerial {
    template <typename... Args> void printf(const char*, Args...) {}
    void println(const char*) {}
};
inline MockSerial Serial;
