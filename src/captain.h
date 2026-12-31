#pragma once
#include "captainart.h"

//shi from voyager.ino
void drawWorld();
void drawPlayer();
void loseLife();

const int CAPHITS = 3; //how many stomps to beat his ahh
bool capOn = false; //ts gonna be true if we in his arena
int capX = 120; //he stands on the right side
float capY = 56; //top hat
int capHits = 0; //how many times player stom,p him
int capSafe = 0; //iframes for him

const char** arenas[3] = {arena1, arena2, arena3}; //one layoutfro each stomp
int capClock = 0; //counts frame bw shots
//removeallballs
void clearCapShots() {
    for (int i = 0; i < MAXAIMED; i++) aimOn[i] = false;
}
//shots one balls at where ya are
void capShoot() {
    for (int i = 0; i < MAXAIMED; i++) {
        if (!aimOn[i]) {
            aimOn[i] = true;
            aimX[i] = capX; //canon arms
            if(boxX > capX + 16) aimX[i] = capX + 28; //behind
            aimY[i] = capY + 32;
            float dx = boxX + 5 - aimX[i];
            float dy = boxY + 7 - aimY[i];
            float dist = sqrt(dx * dx + dy * dy);
            if (dist < 1) dist = 1;
            aimVX[i] = dx / dist * 1.6; //ts gonna be slow than the ship canon ball
            aimVY[i] = dy / dist * 1.6;
            return;
        }
    }
}
//load a layout
void setArena(int number) {
    level = arenas[number];
    clearCapShots();
    capClock = 0;
    COLS = 10; //one sscreen wide
    spawnPirates(); //there are none in here so this removes old
}

//start fight
void startCaptain() {
    capOn = true;
    capHits = 0;
    capSafe = 0;
    capY = 56;
    boxX = 20;
    boxY = 20;
    vy = 0;
    setArena(0);
}

//draw him and hp
void drawCaptain() {
    for (int i = 0; i < MAXAIMED; i++) {
        if (aimOn[i]) drawSprite(ballPic, enemyBallColors, 4, 4, aimX[i], aimY[i]);
    }
    if (capSafe / 5 % 2 == 1) return; //iframe blinking
    bool lookRight = boxX > capX + 16; //why are you behind him to begin with
    drawSprite(captainPic, captainColors, 32, 56, capX, capY, lookRight);
    frame.fillRect(100, 5, 50, 5, ST77XX_BLACK); //empty bar
    frame.fillRect(100, 5, (CAPHITS - capHits) * 50 / CAPHITS, 5, ST77XX_RED);
}

//big balls is ded
void winCaptain() {
    score = score + 10000;
    clearCapShots();
    for (int i = 0; i < 75; i++) { //added explosions to him cuz why tf not
        if (i % 4 == 0) addBoom(capX + random(-4, 20), capY + random(0,44));
        drawBackground(0);
        drawWorld();
        drawCaptain();
        drawPlayer();
        for (int b = 0; b < MAXBOOMS; b++) {
            if (boomTime[b] == 0) continue;
            if (boomTime[b] > 8) {
                drawSprite(boom1Pic, boom1Colors, 16, 16, boomX[b], boomY[b]); // small
            } else {
                drawSprite(boom2Pic, boom2Color, 16, 16, boomX[b], boomY[b]); //big
            }
            boomTime[b] --;
        } 
        tft.drawRGBBitmap(0, 0, frame.getBuffer(), 160, 128);
        delay(20);   
    }
    capOn = false;
    state = WIN; //ending shows in this state
}

//one frame of fight, oldfeet is placed where you were before moving
void moveCaptain(float oldFeet) {
    if (capSafe > 0) { //iframe part when player hit him so he blink
        capSafe--;
        return;
    }
    capClock++;
    if (capClock % (90 - capHits * 20) == 0) capShoot(); //remove this later if gameplay too hard. ts gonna make the boss shoot faster everytime ya stomp
    for (int i = 0; i < MAXAIMED; i++) {
        if (!aimOn[i]) continue;
        aimX[i] = aimX[i] + aimVX[i];
        aimY[i] = aimY[i] + aimVY[i];
        if (aimX[i] < -4 || aimX[i] > 160 || aimY[i] < -4 || aimY[i] > 128) aimOn[i] = false; //doc offcreen
        if (aimOn[i] && touching(boxX + 1, boxY + 1, 8, 12, aimX[i], aimY[i], 4, 4)) {
            aimOn[i] = false;
            loseLife();
            return;
        }
    }
    if (boxX + 10 > capX + 4 && boxX < capX + 28 && boxY + 14 > capY && boxY < capY + 56) {
        if (vy > 0 && oldFeet <= capY + 8) {
            capHits++;
            capSafe = 100; //2secs
            vy = -5;
            if (capHits >= CAPHITS) {
                winCaptain();
            } else {
                setArena(capHits); //new layout in arena
            }
        } else {
            loseLife(); //if ya touched him
        }
    }
}
