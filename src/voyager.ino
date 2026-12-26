#include "map.h"
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
// the is the screen
Adafruit_ST7735 tft(5,2,4); //REAL screen 
GFXcanvas16 frame(160,128); //fake screen so that we can avoid the flicker cuz the screen updates everytime and it would hurt yer eyes
#include "sprites.h"
#include "tiles.h"
#include "gameover.h"
#include "menu.h"
//this will tell is where the hell is box is 
int boxX = 20; // postion from the left edge
float boxY = 59; //postion from the top edge, it's a float cuz there's gonna be gravity in here
float vy = 0; //falling speed, it's a float, same reason as above
unsigned long lastFrame = 0;
bool onGround = false;
int camX = 0; //how far the camera has moved right
int pirateX = 200; //where the pirate is in the level
int pirateY = 98;   //standing on the ground
int pirateDir =1; //1 = walking right, -1 = walking left
bool pirateAlive = true;  //this will be false if he's dea
const int MENU = 0; //title
const int PLAYING = 1; //jame
const int GAMEOVER = 2; //ded
int lives = 3; //lives
int state = MENU;  //screen we on


//setup() is used once to setup the esp32
void setup() {
    pinMode(26,INPUT_PULLUP); //here the 26 pin on the esp32 is the right butoon
    pinMode(27, INPUT_PULLUP); //this will check if A is pressed or not for the jump thingy
    pinMode(25,INPUT_PULLUP);
    pinMode(32, INPUT_PULLUP); //up
    pinMode(33,INPUT_PULLUP); //down
    pinMode(21, INPUT_PULLUP); //start
    tft.initR(INITR_BLACKTAB); //starts the screen
    tft.setRotation(3); //this will flip it the other way around
}

//looping through the frames looping through the frames
void loop() {
   if  (millis() - lastFrame < 20) return; //this is to keep the game at 50 fps, if less that 20 ms has passed then it will leave it
   lastFrame = millis(); //remember when this frame started
    if (state == MENU) {
        drawMenu();
        if(digitalRead(21) == LOW) state = PLAYING; //play if i presss start
        return; //this gonna skip the game if we in menute
    }
   if (state == GAMEOVER) {
    drawGameOver();
    if (digitalRead(21) == LOW) { //as soon as the player press start
        lives = 3;
        pirateAlive = true;
        state = PLAYING;
    }
    return;
   } 
   if (digitalRead(26) == LOW){           //this part is for sidewats movement, this line checks if right button is pressed
    boxX = boxX + 2; //move 2 pixels to the right
    if (hitsTile()) boxX = boxX -2;  //send him back if inside wall
   }
   if (digitalRead(25) == LOW) {   //left buttton is pressed
    boxX = boxX - 2;
    if (hitsTile()) boxX = boxX +2; //again, send him back if inside wall
   }

   if (digitalRead(27) == LOW && onGround) vy = -5.6;    //this part is for jumping. if a is pressed AND (the %% part) the player is on a ground then only the player will jump

   vy = vy + 0.35; //this part is for gravity, falls will acc every frame
   if (vy > 6) vy = 6; //speed limit or he gonna fall throguh a tile
   float oldFeet = boxY + 14;
   boxY = boxY + vy; //moving up up or down with that speed
   onGround = false ; //if in air

   if (hitsTile()) { //this is for checking if he hit the tile
    if (vy > 0) { //moving down then he landed
        int row = (boxY + 13.99) / TILE; //row in feet?
        boxY = row * TILE -14; //top of the tile, minus his height
        onGround = true; //jumping allowed cuz he on ground now
    } else { //if moving up then he bumped his head
        int row = boxY / TILE;  //which row his head
        boxY = (row + 1) * TILE; //will put him just under that tile
    }
    vy = 0; //stop
   }
   if (vy > 0 && (platformAt(boxX, boxY + 13.99) || platformAt(boxX + 9, boxY + 13.99))) {
        int row = (boxY + 13.99) / TILE;
        int top = row * TILE; //top edge of the platform
        if (oldFeet <= top) {
            boxY = top - 14;
            vy = 0;
            onGround = true;
        }
   }

   if (boxY > 140) { //this part is for checking if the guy fell into the pit or not. screen is 128 pixels tall and here i choose 140 to see if he falls through or not (so that there will be a short delay in respawn)
    loseLife(); 
   }
   if (pirateAlive) {
    pirateX = pirateX + pirateDir; //one step
    if (pirateX > 230) pirateDir = -1;  //this thing gonna check if it's too far right. if yes then it iwll go left
    if (pirateX < 110) pirateDir = 1; //same like above but for left

    //this will check if they are checking or not
    if (abs(boxX - pirateX) < 10 && abs(boxY - pirateY) < 14)  {
        if (vy > 0 && oldFeet <= pirateY + 6) { // he comes from above
            pirateAlive = false;  //dead lol
            vy = -4 ; //bouce
        } else { //maybe he touches the side?
            loseLife();
        }
    }
   }
   camX = boxX - 75;     //keeps him in the miiddle of the camera
   if (camX < 0) camX = 0;   //stops at the left edge of the level
   if (camX > COLS * TILE -160) camX = COLS * TILE - 160;    //stop rightttt at the edge
   frame.fillScreen(0x867D); //this one is the fake and the real page to avoid flicker. this line will paint the world blue
   drawWorld(); //ground and the platforms
   drawPirate(); //does what the name suggests
   drawPlayer(); //the player
   for (int i = 0; i < lives; i++) {  //ones per life
    drawSprite(heartPic, heartColors, 8, 8, 5 + i * 12,5); //this gonna place them 12 px apart
   }
   tft.drawRGBBitmap(0, 0, frame.getBuffer(), 160, 128); //shows it on the real screen
}
void drawPlayer() {
    int x = boxX - camX;    //player place on the screen
    int y = boxY;
    drawSprite(playerPic, playerColors, 10, 14, x, y);
    
}

//below func will read the map and draw every tile
void drawWorld() {
    for (int row = 0; row < ROWS; row++){ // this tells to go down them rowss
        for (int  col = 0; col < COLS; col++){ // across every colosmss
            char c = map1[row][col]; //this will get a leetter at one extact spot 
            int x = col * TILE - camX; // slide the tile by camera
            int y = row * TILE;

            if (x < -16 || x > 160) continue; //screw the stuff off the screen

            if (c == '#') { //jround
                if (row > 0 && map1[row - 1][col] == '#') {
                    drawSprite(dirtPic, dirtColors, 16, 16, x, y);   //poop dirt goes here
                } else {
                    drawSprite(groundPic, groundColors, 16, 16, x, y);  //nothing above it so normal grass
                }  
            }
            if (c == '=') drawSprite(platformPic, platformColors, 16, 16, x, y); //pletferm
            if (c == 'F') drawSprite(flagPic, flagColors, 16, 16, x,  y); //flagggggggggggggggggg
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
    return c == '#';
}

//checking if any of the player is inside a tile or not
bool hitsTile(){
    return solidAt(boxX, boxY) || solidAt(boxX + 9, boxY) ||
            solidAt(boxX, boxY + 13.99) || solidAt(boxX + 9, boxY + 13.99);
}
bool platformAt(float px, float py) {
    int col = px / TILE;
    int row = py /TILE;
    if (px < 0 || py < 0 || col >= COLS || row >= ROWS) return false;
    return map1[row][col] == '=';
}

//YAARRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR
void drawPirate() {
    if (!pirateAlive) return; //this makes it so that he doesn't get draw if hes dead
    int x = pirateX - camX;
    int y = pirateY;
    drawSprite(piratePic, pirateColors, 10, 14, x, y);
}

void loseLife() {
    lives = lives - 1;
    boxX = 20;
    boxY = 20;
    vy = 0;
    if (lives == 0) state = GAMEOVER;
}