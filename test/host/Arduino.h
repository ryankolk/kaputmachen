#pragma once

constexpr int LOW = 0, HIGH = 1, INPUT_PULLUP = 2;
extern unsigned long now;
extern int pin;
inline void pinMode(int, int) {}
inline int digitalRead(int) { return pin; }
inline unsigned long millis() { return now; }
inline void delay(unsigned long ms) { now += ms; }
