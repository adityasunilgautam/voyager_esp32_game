#pragma once
#include "shipart.h"
void spawnPirates(); //vpyage.ino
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
int safe = 0; //iframes



//THIS ONE IS FOR PIRATE SHIPSSSS
const int MAXENEMIES = 5;
int enemyX[MAXENEMIES];
int enemyY[MAXENEMIES];
int enemyDir[MAXENEMIES];  //FOR THIS 1 IS RIGHT AND -1 IS LEFT
int enemyReload[MAXENEMIES]; //frames until the evil pirates can shoot back
bool enemyOn[MAXENEMIES];


//THIS ONE IS FOR PIRATE'S BALLSSS
const int MAXSHOTS = 12; //ammo for the pirats
int shotX[MAXSHOTS]; //where
int shotY[MAXSHOTS];
bool shotOn[MAXSHOTS]; //is this is true then the ball is flying, if not then the pirates can shoot



//ROCKKSSSS
const int MAXROCKS = 2; //total rocks
int rockX[MAXROCKS]; //where
int rockY[MAXROCKS];
bool rockOn[MAXROCKS]; //is this true then it's on the screen





//THIS IS EXPLOSIONS
const int MAXBOOMS = 6; //most explosions at once
int boomX[MAXBOOMS]; //where
int boomY[MAXBOOMS];
int boomTime[MAXBOOMS]; //FRAMES LEFT STARTS AT 16 AND 0 IS DONE




//BOSSSSSSSSSSSSSSSSSSS
const int BOSSHEALTH = 60; //hp
bool bossOn = false; //if ts is true then bossfight
int bossX = 64; //top middle cuz ion want him to move sideways
int bossY = -45; //gonna start above from the screen
int bossHealth = BOSSHEALTH;
int bossClock = 0; //ts gonna count frams for shooting and cd
int rockDir[MAXROCKS]; //sideways speed of rocks and 0 is straight down


//aimed balls which  fly at an angle
const int MAXAIMED = 8;
float aimX[MAXAIMED];
float aimY[MAXAIMED];
float aimVX[MAXAIMED]; //sideways speed
float aimVY[MAXAIMED]; //down speed
bool aimOn[MAXAIMED];

//empties the sea and puts you back in the bottom
void clearSea() {
    shipX = 72;
    shipY = 100;
    reload = 0;
    for (int i = 0; i < MAXBALLS; i++) ballOn[i] = false;
    safe = 100; // jod mode for 2 secs
    for (int i = 0; i < MAXENEMIES; i++) enemyOn[i] = false; //no pir rat
    for (int i = 0; i < MAXSHOTS; i++) shotOn[i] = false; //no balls
    for (int i = 0; i < MAXROCKS; i++) rockOn[i] = false; //no rocks
    for (int i = 0; i < MAXBOOMS; i++) boomTime[i] = 0;
    for (int i = 0; i < MAXAIMED; i++) aimOn[i] = false;
    for (int i = 0; i < MAXROCKS; i++) rockDir[i] = 0; //straight rocks
}







//ts gonna start from the beginning
void startShip() {
    shipTime = 0;
    onShip = true;
    bossOn = false; //no boss for now
    clearSea();
}

//ts gonna check if 2 box are touching or not, x and y and width of each
bool touching(int ax, int ay, int aw, int ah, int bx, int by, int bw, int bh) {
    return ax < bx + bw
        && ax + aw > bx
        && ay < by + bh
        && ay + ah > by;
}


//check if something touch your ship or not
bool hitsShip(int x, int y, int w, int h) {
    return touching(shipX + 3, shipY + 4, 10, 18, x, y, w, h); //DO NOT TOUCH THIS FUTURE ME!! ship is 16x24 but we gonna check only 10x18 so that balls can nearly miss you
}



//explosion said megumin
void addBoom(int x, int y) {
    for (int i = 0; i < MAXBOOMS; i++) {
        if (boomTime[i] == 0) {
            boomX[i] = x;
            boomY[i] = y;
            boomTime[i] = 16;
            return;
        }
    }
}




//a pirate shoots balls from this spot
void addShot(int x, int y) {
    for (int i = 0; i < MAXSHOTS; i ++) {
        if (!shotOn[i]) {
           shotOn[i] = true; 
           shotX[i] = x;
           shotY[i] = y;
            return;
        }
    }
}







//hurtlings
void hurtShip() {
    if (safe > 0) return;
    lives = lives - 1;
    safe =100;
    addBoom(shipX, shipY + 4);
    if (lives == 0) state = GAMEOVER; //ded
}








//this will send pirates and rocks at the top
void addEnemies() {
    int wait = 100 - shipTime / 100; //f between pirate
    if (shipTime % wait == 0) {
        for (int i = 0; i < MAXENEMIES; i++) {
            if (!enemyOn[i]) {
                enemyOn[i] = true;
                enemyX[i] = random(0, 145);
                enemyY[i] = -24;
                enemyDir[i] = 1;
                if (random(0, 2) == 0) enemyDir[i] = -1;
                enemyReload[i] = random(30, 80);
                break;
            }
        }
    }




    if (shipTime % 400 == 200) {
    for (int i = 0; i < MAXROCKS; i++) {
        if ( !rockOn[i]) {
            rockOn[i] = true;
            rockX[i] = random(0, 145);
            rockY[i] = -16;
            break;
            }
        }
    }
}





//moves the pirates and the rock
void moveEnemies() {
    for (int i = 0; i < MAXENEMIES; i++) {
        if  (!enemyOn[i]) continue;   //if it's not there then skip it
        if (shipTime % 2 == 0) {
            enemyY[i] ++;
            enemyX[i] = enemyX[i] + enemyDir[i]; //ts for sideways
        }
        if (enemyX[i] <= 0) enemyDir[i] = 1;
        if (enemyX[i] >= 144) enemyDir[i] = -1;
        if (enemyY[i] > 128) enemyOn[i] = false;

        enemyReload[i]--;    //HE'S GOT A GUN!!!!!!!!!
        if (enemyReload[i] <= 0 && enemyY[i] > 0 && enemyY[i] < 80) {
            addShot(enemyX[i] + 6, enemyY[i] + 24);
            enemyReload[i] = random(70, 130);
        }
        if (hitsShip(enemyX[i] + 2, enemyY[i] + 2, 12, 20)) {
            enemyOn[i] = false;
            addBoom(enemyX[i], enemyY[i] + 4);
            hurtShip();
        }
    }
    for (int i = 0; i < MAXROCKS; i++) {
        if (!rockOn[i]) continue;
        rockY[i]++;
        rockX[i] = rockX[i] + rockDir[i]; //for side too in boss fight
        if (rockY[i] > 128) rockOn[i] = false;
        if (hitsShip(rockX[i] + 2, rockY[i] + 2, 12, 12)) hurtShip();
    }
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
    if (digitalRead(33) == LOW && shipY < 104) shipY = shipY +2; //down
    if (safe > 0) safe--; //time for the safe time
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
        if (!ballOn[i]) continue; //if not flying then skip
        ballY[i] = ballY[i] - 4;
        if (ballY[i] < 0) ballOn[i] = false; //off the top
        for (int e = 0; e < MAXENEMIES; e++) {
            if (ballOn[i] && enemyOn[e] && touching(ballX[i], ballY[i], 4, 4, enemyX[e], enemyY[e], 16, 24)) {
                ballOn[i] = false; //balls gone
                enemyOn[e] = false; //pirate ded
                score = score + 1000;
                if (bossOn && lives < 4 && random(0, 2) == 0) lives++;
                addBoom(enemyX[e], enemyY[e] + 4);
            }
        }
        for (int r = 0; r < MAXROCKS; r++) {
            if (ballOn[i] && rockOn[r] && touching(ballX[i], ballY[i], 4, 4, rockX[r], rockY[r], 16, 16)) {
                ballOn[i] = false;
            }
        }
    }
    for (int i = 0; i < MAXBALLS; i++) { //ts gonna check if you hit the bass
        if (bossOn && ballOn[i] && touching(ballX[i], ballY[i], 4, 4, bossX + 3, bossY, 26, 36)){
            ballOn[i] = false;
            bossHealth--;
            addBoom(ballX[i] - 6, ballY[i] - 6);
        }
    }
        for (int i = 0; i < MAXSHOTS; i++) { //use the pirates balls
            if (!shotOn[i]) continue;
            shotY[i] = shotY[i] + 2; //fly down
            if (shotY[i] > 128) shotOn[i] = false; //off bottom/
            if (shotOn[i] && hitsShip(shotX[i], shotY[i], 4, 4)) { //you hit
                shotOn[i] = false;
                hurtShip();
        }
    }
}





//draw everything back-front
void drawShipLevel() {
    drawSea();
    for (int i = 0; i < MAXROCKS; i++) { //for rocks
        if (rockOn[i]) drawSprite(rockPic, rockColors, 16, 16, rockX[i], rockY[i]);
    }
    for (int i = 0; i < MAXENEMIES; i++) { //ships pirats
        if (enemyOn[i]) drawSprite(enemyPic, enemyColours, 16, 24, enemyX[i], enemyY[i]);
    }
    if (bossOn) drawSprite(bossPic, bossColors, 32, 45, bossX, bossY); //boss
    for (int i = 0; i < MAXAIMED; i++) { //his balls
        if (aimOn[i]) drawSprite(ballPic, enemyBallColors, 4, 4, aimX[i], aimY[i]);    
    }
    for (int i = 0; i < MAXSHOTS; i++) { //balls
        if (shotOn[i]) drawSprite(ballPic, enemyBallColors, 4, 4, shotX[i], shotY[i]);
    }
    for (int i = 0; i < MAXBALLS; i++) {
        if (ballOn[i]) drawSprite(ballPic, ballColors, 4, 4, ballX[i], ballY[i]);
    }
    if (safe / 5 % 2 == 0) {
        drawSprite(shipPic, shipColors, 16, 24, shipX, shipY);
    }
    for (int i = 0; i < MAXBOOMS; i++) {
        if (boomTime[i] == 0) continue;
        if (boomTime[i] > 8) {
            drawSprite(boom1Pic, boom1Colors, 16, 16, boomX[i], boomY[i]);
        } else {
            drawSprite(boom2Pic, boom2Color, 16, 16, boomX[i], boomY[i]);
        }
        boomTime[i]--;
    }
    for (int i = 0; i < lives; i++) {
        drawSprite(heartPic, heartColors, 8, 8, 5 + i * 12, 5);
 }

frame.fillRect(50, 7, 100, 4, ST77XX_BLACK); //bar empy
if (bossOn) {
    frame.fillRect(50, 7, bossHealth * 100 / BOSSHEALTH, 4, ST77XX_RED); //boss hp
} else {
    frame.fillRect(50, 7, shipTime / (SHIPTIME / 100), 4, ST77XX_YELLOW); //distance how faar ya at
}
drawScore(50, 14);
if (bright < 16) { //fading in
    dimFrame(bright);
    bright++;
  }
  tft.drawRGBBitmap(0, 0, frame.getBuffer(), 160, 128); //reveal ts
}





//big balls arrives
void startBoss() {
    bossOn = true;
    bossY = -45;
    bossHealth = BOSSHEALTH;
    bossClock = 0;
    savedScore = score; //save em points
}


//gonna shoot one ball at where you are so that it wont follow you like a heat seeking missle
void aimShot() {
    for (int i = 0; i < MAXAIMED; i++) {
        if (!aimOn[i]) {
            aimOn[i] = true;
            aimX[i] = bossX + 14; //middle canon
            aimY[i] = bossY + 45;
            float dx = shipX + 6 - aimX[i]; //how far sideways to you
            float dy = shipY + 10 - aimY[i]; //how far down to u
            float dist = sqrt(dx * dx + dy * dy); //straight line distance
            if (dist < 1) dist = 1; //never div by 0
            aimVX[i] = dx / dist * 2; //speed 2 in my direction
            aimVY[i] = dy / dist * 2;
            return;
         }
    }
}

//pirates and rocks coming up as side dishes
void addSideEnemies() {
    int side = random(8, 44); //somewhere L
    if (random(0, 2) == 0) side = random(100, 136); //somehwere r

    if (bossClock % 150 == 100) { //a pi rate every 3 secs
        for (int i = 0; i < MAXENEMIES; i++) {
            if (!enemyOn[i]) {
                enemyOn[i] = true;
                enemyX[i] = side;
                enemyY[i] = - 24; //js abv the scr
                enemyDir[i] = 0; //0 is no sidwwts no straight down
                enemyReload[i] = random(60, 100);
                break;
            }
        }    
    }
    if (bossClock == 200) { //one rock each round
        for (int i = 0; i < MAXROCKS; i++) {
            if(!rockOn[i]) {
                rockOn[i] = true;
                rockX[i] = side;
                rockY[i] = -16; //js above the screen
                rockDir[i] = 0; //straight down
                break;
            }
        }    
    }
}
    void moveBoss() {
    if (bossY < 18) { //still sailing in
        bossY++;
        return;
    }
    if (bossClock < 350 && bossClock % 50 == 0) aimShot(); //7 secs 1 shot each
    addSideEnemies();
    bossClock++;
    if (bossClock >= 450) bossClock = 0; //2secs cd

    for (int i = 0; i < MAXAIMED; i++) { //move his balls
        if (!aimOn[i]) continue;
        aimX[i] = aimX[i] + aimVX[i];
        aimY[i] = aimY[i] + aimVY[i];
        if (aimX[i] < -4 || aimX[i] > 160 || aimY[i] < -4 || aimY[i] > 128) aimOn[i] = false; //doc off screen 
        if (aimOn[i] && hitsShip(aimX[i], aimY[i], 4, 4)) {
            aimOn[i] = false;
            hurtShip();
        }
    }
    if (hitsShip(bossX + 4, bossY, 24, 36)) hurtShip(); //don't touch im
}



   


//big balls is fucking ded ;-;
void winBoss() {
    score = score + 5000;
    for (int i = 0; i < MAXENEMIES; i++) enemyOn[i] = false; //everything vaporized
    for (int i = 0; i < MAXROCKS; i++) rockOn[i] = false;
    for (int i = 0; i < MAXSHOTS; i++) shotOn[i] = false;
    for (int i = 0; i < MAXAIMED; i++) aimOn[i] = false;
    for (int i = 0; i < 75; i++) { //they're gonna have to glue you back together! IN HELL!
        if (i % 4 == 0) addBoom(bossX + random(-4, 20), bossY + random(0, 32));
        drawShipLevel();
        delay(20);
    }
    fadeOut();
    showStory("THE DEFENSE SHIP IS DOWN,","ON TO THEIR HIDEOUT!");
    showStory("YOUR SCORE", String(score).c_str());
    onShip = false;
    bossOn = false;
    lives = 3;
    level = map2; //hideoutofpirats
    COLS = 200;
    boxX = 20;
    boxY = 20;
    vy = 0;
    spawnPirates();
    savedScore = score; //die and keep yer points
    bright = 0;
    state = PLAYING;
};



//ONE FRAME of the ship level
void playShip() {
    moveShip();
    if (bossOn) {
        moveBoss();
    } else {
        addEnemies();
    }
    moveEnemies();
    moveBalls();
    drawShipLevel();
    shipTime++;
    if (!bossOn && shipTime >= SHIPTIME) startBoss(); //filled bar
    if (bossOn && bossHealth <= 0) winBoss(); //ded
}

