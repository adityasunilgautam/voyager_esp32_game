#pragma once //no loading it twice
#include "title.h" // title here
//this gona be the title screen
void drawMenu(){
    frame.fillScreen(ST7735_BLUE);  //sky
    frame.fillRect(0, 112, 160, 16, 0x0010);

    //this gonna draw the title at one pix at a time
    for (int y = 0; y < 128; y++) {
        for (int x = 0; x < 160; x++) {
            uint16_t c = titleImage[y * 160 + x]; //colour
            if (c != SEE_THROUGH) frame.drawPixel(x, y, c); //lets the transparent parts of the image be transparent
        }
    }
    
    if (millis() / 500 % 2 == 0) {
        frame.setTextColour(ST77XX_WHITE);
        frame.setTextSize(1);
        frame.setCursor(47,1117);
        frame.print("press START!");
    } 
    tft.drawRGBbitmap(0, 0, frame.getBuffer(), 160, 128) //show it on screen
}