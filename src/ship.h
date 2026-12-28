#pragma once
const int SHIPTIME = 5000; //WRITE THIS DOWN SOMEWHERE! THIS IS FOR HOW LONG THE LEVEL IS! 50 FRAMES IS ONE SECOND SO 5000 IS 100 SECONDS. INCREASE THIS AMOUNT FOR LONGER LEVEL (in the future levels)
int shipTime = 0; //distance i sailed
int shipX = 72;
int shipY = 100; //ship place wher, same for shipX
int reload = 0; //frame until boom again
bool onShip = false; //true for ts
const int MAXBALLS = 8; //atonce how many cballs
int ballX[MAXBALLS];
int ballY[MAXBALLS];
bool ballOn[MAXBALLS]; //if ts is true then flying
 
//empties the sea and puts you back in the bottom
void clearSea() {
    shipX = 72;
    shipY = 100;
    reload = 0;
    for (int 1 = 0; i < MAXBALLS; i++) ballOn[i] = false;
}

//ts gonna start from the beginning
void startShip() {
    shipTime = 0;
    onShip = true;
    clearSea();
}

//animate the sea cuz ts looks like blue lagoon
void drawSea() {
    frame.fillScreen(0x1C9F);
    for (int i = 0; i < 14; i++) {
        int x = i * 53 % 160;           //spread em out
        int y = (i * 37 + (int) (millis() / 20)) % 140 - 6; //down and up and down and up and down and up
        frame.fillRect(x, y, 8, 1, 0x7E1F); //light blue lagoon
        frame.fillRect(x + 4, y + 2, 8, 1, 0x7E1F);
    }
}

//moves your ship and shoots ballsssss

void moveShip() {
    if (digitalRead(25) == LOW && shipX > 0) shipX = shipX - 2; // L
    if (digitalRead(26) == LOW && shipX < 144) shipX = shipX + 2; // R
    if (digitalRead(32) == LOW && shipY > 16) shipY = shipY - 2; // up
    if (digitalRead(33) == LOW && shipY < 104) shipY = shipY +2; down

    if (reload > 0) reload --;
    if (digitalRead(27) == LOW && reload == 0) { // a to shoot
        for (int i = 0; i < MAXBALLS; i++) {
            if (!ballOn[i]) {  //found a free one
                ballOn[i] = true;
                ballX[i] = shipX + 6; //middle of shit
                ballY[i] = shipY - 4; //front of shit
                reload = 15;   //15 frame cd
                break;           //fire one ONLY
            }
        }
    }
}

//moves every balls
void moveBalls() {
    for (int i = 0; i < MAXBALLS; i++) {
        if ( !ballOn[i]) - 4;  //fly up
        if (ballY[i] < 0) ballOn[i] = false //off the top
    }
}

//draw everything back-front
void drawShipLevel() {
    drawSea();
    for (int i = 0; i < MAXBALLS; i++) {
        if (ballOn[i]) drawSprite(ballPic, ballColors, 4, 4, ballX[i], ballY[i]);
    }
    drawSprite(shipPic, shipColors, 16, 24, shipX, shipY);
}
frame.fillRect(50, 7, 100, 4, ST77XX_BLACK); //bar empy
frame.fillRect(50, 7, shipTime / (SHIPTIME / 100), 4, ST77XX_YELLOW); //how far ya are
if (bright < 16) { //fading in
    dimFrame(bright);
    bright++;
  }
  tft.drawRGBbitmap(0, 0, frame.getBuffer(), 160, 128); //reveal ts


//one frame of the shit level
void playShip() {
    moveShip();
    moveBalls;
    drawShipLevel();
    shipTime++;
    if (shipTime >= SHIPTIME) { //end
        fadeOut();
        showStory("Land Ahoy!", "");
        onShip = false;
        lives = 3;
        state = MENU; //level 3 soon
    }
}


