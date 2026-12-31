#include "map.h"
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
// the is the screen
Adafruit_ST7735 tft(5,2,4); //REAL screen 
GFXcanvas16 frame(160,128); //fake screen so that we can avoid the flicker cuz the screen updates everytime and it would hurt yer eyes
#include "sprites.h"
#include "background.h"
#include "tiles.h"
#include "gameover.h"
#include "menu.h"
#include "story.h"
//this will tell is where the hell is box is 
int boxX = 20; // postion from the left edge
float boxY = 59; //postion from the top edge, it's a float cuz there's gonna be gravity in here
float vy = 0; //falling speed, it's a float, same reason as above
unsigned long lastFrame = 0;
bool onGround = false;
int camX = 0; //how far the camera has moved right
const int MAXPIRATES = 10; //max pi-rats
int pirateX[MAXPIRATES];
int pirateY[MAXPIRATES];
int pirateHome[MAXPIRATES]; //start and stay near it
int pirateDir[MAXPIRATES]; //1 = rigth, -1 = left
bool pirateAlive[MAXPIRATES]; //false if he dead
int pirateCount = 0; //how many this level got
const int MENU = 0; //title
const int PLAYING = 1; //jame
const int GAMEOVER = 2; //ded
const int WIN = 3;
const int SHIP = 4; //for the shit battle
int lives = 3; //lives
int score = 0; //points that are useful for NOTHING!!!!!!!
int savedScore = 0; //points when this level start

//write em points at ts point in screen
void drawScore(int x, int y) {
    frame.setTextColor(ST77XX_BLACK);
    frame.setTextSize(1);
    frame.setCursor(x,y);
    frame.print(score);
}
int state = MENU;  //screen we on
bool facingLeft = false; //to check which way the player lookssss
#include "ship.h"
#include "captain.h"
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
    spawnPirates();
}


//looping through the frames looping through the frames
void loop() {
   if  (millis() - lastFrame < 20) return; //this is to keep the game at 50 fps, if less that 20 ms has passed then it will leave it
   lastFrame = millis(); //remember when this frame started
    if (state == MENU) {
        drawMenu();
        if(digitalRead(21) == LOW) { //play if i presss start
            fadeOut();
            showStory("PIRATES HAVE STOLEN", "YOUR LOOT!");
            showStory("GET TO THEIR LAND!", "");
            bright = 0; //dark levle
            score = 0;
            savedScore = 0;
            level = map1; //back to first level
            COLS = 100;
            lives = 3;
            boxX = 20;
            boxY = 20;
            vy = 0;
            spawnPirates(); //ded on land
            state = PLAYING;
        }
        return; //this gonna skip the game if we in menute
    }
   if (state == GAMEOVER) {
    drawGameOver();
    if (digitalRead(21) == LOW) { //as soon as the player press start
        lives = 3;
        score = savedScore; //ts gonna lose this levels point only
        if (onShip) {
            bool wasBoss = bossOn; //ts gonna check if we fight boss
            startShip(); //ded on land so restart sea
            if (wasBoss) startBoss(); //im gonna cheat with ts cuz aint no damn way im gonna fight the boss on this hsitty controller (TS WILL SEND YOU BACK TO THE BOSS IF YOU DIE)
            state = SHIP;
        } else {
            spawnPirates(); //ded on land
            if (capOn) startCaptain(); //ded at cap
            state = PLAYING;
        }
    }
    return;
   }
   if (state == WIN) {
    fadeOut();
    bright = 0; //whatever comes next fade in
    lives = 3;
    if (level == map1) { //island finish go fish
        showStory("THE PIRATES ARE ON", "ANOTHER ISLAND!");
        showStory("GET ON YOUR BOAT!!!", "");
        savedScore = score;
        startShip();
        state = SHIP;
    } else if (level == map2) { //hideout
        showStory("YOU FOUND", "THE CAPTAIN!");
        savedScore = score;
        startCaptain();
        state = PLAYING;
    } else { //finish the hideout, you win game!
        showStory("YOU GOT YOUR", "LOOT BACK!");
        showStory("YOUR SCORE", String(score).c_str());
        showStory("THANK YOU!!!", "");
        state = MENU;
        }
        return;
        }
   if (state == SHIP) {
    playShip();
    return;
   }
    
   if (digitalRead(26) == LOW){           //this part is for sidewats movement, this line checks if right button is pressed
    facingLeft = false; //looking right
    boxX = boxX + 2; //move 2 pixels to the right
    if (hitsTile()) boxX = boxX -2;  //send him back if inside wall
   }
   if (digitalRead(25) == LOW) {   //left buttton is pressed
    facingLeft  = true; //looking left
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
   int midCol = (boxX + 5) / TILE;
   int midRow = (boxY + 7) / TILE;
   if (midRow < ROWS && level[midRow][midCol] == 'F') state = WIN;  //yay touched the flag
   for (int i = 0; i < pirateCount; i++) {//for ever pirate
    if (!pirateAlive[i]) continue; //if he is ded then forget him

    if (pirateX[i] > pirateHome[i] + 40) pirateDir[i] = -1; //righjt too much
    if (pirateX[i] < pirateHome[i] - 40) pirateDir[i] = 1;  //left too much

    //front feet check
    int front = pirateX[i] - 1;
    if (pirateDir[i] == 1) front = pirateX[i] + 10;
    bool floorAhead = solidAt(front, pirateY[i] + 15) || platformAt(front, pirateY[i] + 15);

    if (!floorAhead || solidAt(front, pirateY[i] + 7)) {
        pirateDir[i] = -pirateDir[i]; //edge or wall then turn 
    } else {
        pirateX[i] = pirateX[i] + pirateDir[i]; //one step
    }
    
    //touching the player????????????????????????
    if (abs(boxX - pirateX[i]) < 10 && abs(boxY - pirateY[i]) < 14) {
        if (vy > 0 && oldFeet <= pirateY[i] + 6) {
            pirateAlive[i] = false; //ded
            score = score + 1000;
            vy = -4; //bouce
        } else {
            loseLife(); 
        }
    }
}
    if (capOn) moveCaptain(oldFeet); //mista balls strikes 
   camX = boxX - 75;     //keeps him in the miiddle of the camera
   if (camX < 0) camX = 0;   //stops at the left edge of the level
   if (camX > COLS * TILE -160) camX = COLS * TILE - 160;    //stop rightttt at the edge
   drawBackground(camX);
   drawWorld(); //ground and the platforms
   drawPirate(); //does what the name suggests
   if (capOn) drawCaptain();
   drawPlayer(); //the player
   for (int i = 0; i < lives; i++) {  //ones per life
    drawSprite(heartPic, heartColors, 8, 8, 5 + i * 12, 5);
   }
   drawScore(50,5); //next to hearts the score
    if (bright < 16) { //ts still fading in?
        dimFrame(bright);
        bright++; //a bit brighter for the next frame
   }
   tft.drawRGBBitmap(0, 0, frame.getBuffer(), 160, 128); //shows it on the real screen
}
void drawPlayer() {
    int x = boxX - camX;    //player place on the screen
    int y = boxY;
    bool walking = digitalRead(25) == LOW || digitalRead(26) == LOW; // again, l or r 
    if (!walking) {
        drawSprite(playerPic, playerColors, 10, 14, x, y, facingLeft); //aura farmning
    } else if (millis() / 120 % 2 == 0) {
        drawSprite(playerWalk1, playerColors, 10, 14, x ,y ,facingLeft); //pme leg up
    } else {
        drawSprite(playerWalk2, playerColors, 10, 14, x, y, facingLeft); //second leg up
    }
}

//below func will read the map and draw every tile
void drawWorld() {
    for (int row = 0; row < ROWS; row++){ // this tells to go down them rowss
        for (int  col = 0; col < COLS; col++){ // across every colosmss
            char c = level[row][col]; //this will get a leetter at one extact spot 
            int x = col * TILE - camX; // slide the tile by camera
            int y = row * TILE;

            if (x < -16 || x > 160) continue; //screw the stuff off the screen

            if (c == '#') { //jround
                if (row > 0 && level[row - 1][col] == '#') {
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
    char c = level[row][col];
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
    return level[row][col] == '=';
}

//YAARRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR
void drawPirate() {
   for (int i = 0; i < pirateCount; i++) { //draw every pirate
    if (!pirateAlive[i]) continue; //dead? don't draw him
    int x = pirateX[i] - camX;
    int y = pirateY[i];
    if (x < -10 || x > 160) continue; //off screen'ed
    if (millis() / 200 % 2 == 0) {
        drawSprite(pirateWalk1, pirateColors, 10, 14, x, y, pirateDir[i] == -1); //1 leg up
    } else {
        drawSprite(pirateWalk2, pirateColors, 10, 14, x ,y, pirateDir[i] == -1); // 2nd leg
    }
   }
}

void loseLife() {
    lives = lives - 1;
    boxX = 20;
    boxY = 20;
    vy = 0;
    if (lives == 0) state = GAMEOVER;
}

//check every P in map and puts a pirate there
void spawnPirates() {
    pirateCount = 0;
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            if (level[row][col] == 'P' && pirateCount < MAXPIRATES) {
                pirateX[pirateCount] = col * TILE + 3;
                pirateY[pirateCount] = row * TILE + 2; //feetonground
                pirateHome[pirateCount] = pirateX[pirateCount];
                pirateDir[pirateCount] = 1;
                pirateAlive[pirateCount] = true;
                pirateCount++; //next
            }
        }
    }
}