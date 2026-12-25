#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
// the is the screen
Adafruit_ST7735 tft(5,2,4); //REAL screen 
GFXcanvas16 frame(160,128); //fake screen so that we can avoid the flicker cuz the screen updates everytime and it would hurt yer eyes
//this will tell is where the hell is box is 
int boxX = 75; // postion from the left edge
int boxY = 59; //postion from the top edge
//setup() is used once to setup the esp32
void setup() {
    pinMode(26,INPUT_PULLUP); //here the 26 pin on the esp32 is the right butoon
    pinMode(25,INPUT_PULLUP);
    pinMode(32, INPUT_PULLUP); //up
    pinMode(33,INPUT_PULLUP); //down
    tft.initR(INITR_BLACKTAB); //starts the screen
    tft.setRotation(3); //this will flip it the other way around
}

//looping through the frames looping through the frames
void loop() {
    if (digitalRead(26) == LOW) boxX = boxX + 2; //this will check input and update the screen, for right 
    if (digitalRead(25) == LOW) boxX = boxX - 2; // same as above but for left
    if (digitalRead(32) == LOW) boxY = boxY -2;
    if (digitalRead(33) == LOW) boxY = boxY + 2;
    boxX = constrain(boxX,0,150); //this will make it stay on the screen sideways
    boxY = constrain(boxY,0,118); //this will stay on the screen up and down
    //draw on the fake hidden page, but nothing shows on the real screen
    frame.fillScreen(ST7735_BLUE); //wipe it blue
    frame.fillRect(boxX,boxY, 10, 10, ST77XX_YELLOW); //x,y, width, height, colour
    //this will copy the finished hidden page to the real screen
    tft.drawRGBBitmap(0,0, frame.getBuffer(), 160, 128);
    delay(20); //delay so it isn't too fast
}