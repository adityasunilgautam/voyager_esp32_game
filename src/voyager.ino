#include "map.h"
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
// the is the screen
Adafruit_ST7735 tft(5,2,4); //REAL screen 
GFXcanvas16 frame(160,128); //fake screen so that we can avoid the flicker cuz the screen updates everytime and it would hurt yer eyes
//this will tell is where the hell is box is 
int boxX = 20; // postion from the left edge
float boxY = 59; //postion from the top edge, it's a float cuz there's gonna be gravity in here
float vy = 0; //falling speed, it's a float, same reason as above
unsigned long lastFrame = 0;
bool onGround = false;
//setup() is used once to setup the esp32
void setup() {
    pinMode(26,INPUT_PULLUP); //here the 26 pin on the esp32 is the right butoon
    pinMode(27, INPUT_PULLUP); //this will check if A is pressed or not for the jump thingy
    pinMode(25,INPUT_PULLUP);
    pinMode(32, INPUT_PULLUP); //up
    pinMode(33,INPUT_PULLUP); //down
    tft.initR(INITR_BLACKTAB); //starts the screen
    tft.setRotation(3); //this will flip it the other way around
}

//looping through the frames looping through the frames
void loop() {
    drawPlayer();
    if (digitalRead(26) == LOW) boxX = boxX + 2; //this will check input and update the screen, for right 
    if (digitalRead(25) == LOW) boxX = boxX - 2; // same as above but for left
    if (digitalRead(27) == LOW && boxY == 98) vy = -5.6; //there is two && here so that it checks if a is pressed AND if it's on the ground, if either of them are false then it won't work
    boxX = constrain(boxX,0,150); //this will make it stay on the screen sideways
    
    vy = vy + 0.35; //this is gravity which accelerates like real life (the speed grows every frame)
    boxY = boxY + vy; //this will move the square by that speed, which is plus = down, minus = up
    if (boxY > 98){  //this thing will check if it's under the ground or not
        boxY = 98;  //put ts back again
        vy = 0; //this will stop falling
    }
    
    //draw on the fake hidden page, but nothing shows on the real screen
    frame.fillScreen(ST7735_BLUE); //wipe it blue
    drawWorld(); //now this will draw the level
   drawPlayer(); //draw them sailor
    //this will copy the finished hidden page to the real screen
    tft.drawRGBBitmap(0,0, frame.getBuffer(), 160, 128);
    delay(20); //delay so it isn't too fast
}

void drawPlayer() {
    int x = boxX;
    int y = boxY;
    frame.fillRect(x + 1, y, 8, 3, ST77XX_RED); //this one is for the bandana
    frame.fillRect(x + 1, y + 3, 8, 4, 0xFE34); //face color
    frame.fillRect(x + 7, y + 3, 1, 2, ST77XX_BLACK); //eyessss
    frame.fillRect(x, y + 7, 10, 5, 0x0010); //this one is for the shirt which is dark bule
    frame.fillRect(x + 1, y + 12, 3, 2, ST7735_BLACK); //LEFT BOOT
    frame.fillRect(x + 6, y + 12, 3, 2, ST77XX_BLACK); //RIght boot
}

//below func will read the map and draw every tile
void drawWorld() {
    for (int row = 0; row < ROWS; row++){ // this tells to go down them rowss
        for (int  col = 0; col < COLS; col++){ // across every colosmss
            char c = map1[row][col]; //this will get a leetter at one extact spot 
            int x = col * TILE; //tile number = pixels
            int y = row * TILE;

            if (c == '#'){
                frame.fillRect(x, y, 16, 16, 0x8AC7); //brwon dirt
                frame.fillRect(x, y, 16, 4, ST77XX_GREEN); //greeeeeeen
            }
            if (c == '='){
                frame.fillRect(x, y, 16, 6, 0xB3E8); //thjs is the wooden platform.
            }
        }
    }
}


//this will check if there is a soild tile (# or =) at this pixel
bool solidAt(float px, float py){
    int col = px / TILE; //again, pixels = tile number
    int row = py / TILE;
    if (py < 0 || row >= ROWS) return false; //checks if the player is abov or below the map. this tells us if they are in air
    if (px < 0 || col >= COLS) return true; // checks if the player is left or right of the map for the wall
    char c = map1[row][col];
    return c == '#' || c == '=';
}

//checking if any of the player is inside a tile or not
bool hitsTile(){
    return solidAt(boxX, boxY) || solidAt(boxX + 9, boxY) ||
            solidAt(boxX, boxY + 13.99) || solidAt(boxX + 9, boxY + 13.99);
}
