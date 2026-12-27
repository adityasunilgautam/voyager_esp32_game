#pragma once //no loading it twice
#include "title.h" // title here
//this gona be the title screen
void drawMenu(){
    frame.fillScreen(ST7735_BLUE);  //sky
    frame.fillRect(0, 112, 160, 16, 0x0010);

    //this gonna draw the title at one pix at a time
    for (int y = 0; y < TITLE_H; y++) {
        for (int x = 0; x < TITLE_W; x++) {
            char c = titleImage[y][x]; //letter
            if (c != '.') frame.drawPixel(x, y, titleColor(c)); //lets the transparent parts of the image be transparent
        }
    }
    
    if (millis() / 500 % 2 == 0) {
        frame.setTextColor(ST77XX_WHITE);
        frame.setTextSize(1);
        frame.setCursor(47,117);
        frame.print("press START!");
    } 
    tft.drawRGBBitmap(0, 0, frame.getBuffer(), 160, 128); //show it on screen
}

//this gonna be the jame over scrreen
void drawGameOver() {
    drawSprite(overPic, overColors, 160, 128, 0, 0);
    tft.drawRGBBitmap(0,0, frame.getBuffer(), 160, 128); //shows it when player is dead
}

//gg
void drawWin() {
    frame.fillScreen(ST77XX_BLACK);
    frame.setTextColor(ST77XX_YELLOW);
    frame.setTextSize(2);
    frame.setCursor(8, 45);
    frame.print("LEVEL CLEAR!");
    frame.setTextColor(ST77XX_WHITE);
    frame.setTextSize(1);
    frame.setCursor(47, 80);
    frame.print("press START!");
    tft.drawRGBBitmap(0, 0, frame. getBuffer(), 160, 128);
}