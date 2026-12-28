#pragma once
int bright = 16; //ts gonna be used to make the fade screen transition. 16 is normal and 0 is black

//ts gonna make the HIDDEN page darker
void dimFrame(int level) {
    uint16_t* p = frame.getBuffer(); //px in long lsit
    for (int i = 0; i < 160 * 128; i++) {
        int r = (p[i] >> 11) * level / 16; //r
        int g = ((p[i] >> 5) & 63) * level / 16; //g
        int b = (p[i] & 31) * level / 16; //b
        p[i] = (r << 11) | (g << 5) | b;   //ts gonna put them back 
    }
}

//fade it to black
void fadeOut() {
    for (int i = 0; i < 12; i++) {
        dimFrame(12); //slow trans inot black
        tft.drawRGBBitmap(0, 0, frame.getBuffer(), 160, 128);
        delay(30);
    }
}

//2 text lines 
void drawStory(const char* line1, const char* line2, int level) {  //level is brightness
    int r = 31 * level / 16;
    int g = 63 * level / 16;
    int b = 31 * level / 16;
    frame.fillScreen(ST77XX_BLACK);
    frame.setTextSize(1);
    frame.setTextColor((r << 11) | (g << 5) | b); //black,grey,white
    frame.setCursor((160 - strlen(line1) * 6) / 2, 52); //6 px wide each
    frame.print(line1);
    frame.setCursor((160 - strlen(line2) * 6) / 2, 66);
    frame.print(line2);
    tft.drawRGBBitmap(0, 0, frame.getBuffer(), 160, 128);
}

//the text gonna fade in then it will wait for a while then leave 

void showStory(const char* line1, const char* line2) {
    for (int i = 0; i <= 16; i++) { //fade in
        drawStory(line1, line2, i);
        delay(30);
    }
    delay(1500); //delay so i can read the text
    for (int i = 16; i >= 0; i--) { //fade out
        drawStory(line1, line2, i);
        delay(30);
    }
}