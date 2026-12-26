#pragma once
#include <Arduino.h>

//big ahh title map below

const int TITLE_W = 155; //how wide
const int TITLE_H = 111; //how tall

//colors!
uint16_t titleColor(char c) {
    if (c == '#') return 0x0000;
    if (c == 'y') return 0xFDE0;
    if (c == 'o') return 0xFC80;
    if (c == "b") return 0x4060;
    if (c == 'r') return 0x9221;
    if (c == 'w') return 0xAC0D;
    return 0;
}
const char* 