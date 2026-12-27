#pragma once
//REMEMBER THIS FOR FUTURE EVENTS LIKE VOYAGE!!!!
//pic = picture (rows of letters)
//colors (DON'T USE COLOURS) = the list of colors for that picture
//w, h = how wide and how tall the pic is
//x y, location of it's top left corner
//draws picture. a = colors [0], b = colors[1], c = colors[2]
void drawSprite(const char* pic[], uint16_t colors[], int w, int h, int x, int y, bool flip = false) {  //basically, helps in flipping
    for (int row = 0; row < h; row++) { //down the row
        for (int col = 0; col < w; col++) { //across the row
            char c = pic[row][col]; //letter dections
            if (flip) c = pic[row][w - 1 - col]; //again,ts gonna help in flipping (reads the row backwards)
            // '.' is see through, c - 'a' turns the letter into number and that number picks the colors from the list
            if (c != '.') frame.drawPixel(x + col, y + row, colors[c - 'a']);
        }
    }
}


//THIE ONE IS FOR THE HEARTTT!!!! A IS RED AND B IS DARK RED SHADOW 

uint16_t heartColors[] = {0xF800, 0x6041};
const char* heartPic[8] = {
    "........",
    ".aa..aa.",
    "aaaaaaaa",
    "aaaaaaab",
    ".aaaaab.",
    ".aaaaab.",
    "..aaab..",
    "...ab...",
};


//THIS ONE IS FOR THE PLAYER/ VOYAGER (choose one name soon) a is dark blye, b is blue c is brown d is orange e is black f is dark brown and g is navy
uint16_t playerColors[] = {0x0025, 0x00FF, 0x8A60, 0xFC80, 0x0000, 0x3000, 0x0049};
const char* playerPic[14] = {
    ".abbbbbbb.",
    "abbbbbbbbb",
    "cdddeddedd",
    "cdddeddedd",
    "cddddddddd",
    ".ccdededd.",
    "...cded...",
    "dffffddffd",
    "dffffddffd",
    "dffffddffd",
    ".ffffddff.",
    ".aggg.agg.",
    ".aggg.agg.",
    ".aggg.agg.",
};



//THIS ONE IS FOR THE PIRATE!!!!!!! a is red b is white c is skin d is black e is red/pink strips and f is navy
uint16_t pirateColors[] = {0xF800, 0xFFFF, 0xE655, 0x0000, 0xFCD3, 0x0049};
const char* piratePic[14] = {
    ".aaabaaab.",
    "abaaaaaaaa",
    "cccdddcbbb",
    "cccdddcbbd",
    "cccdddcbbb",
    "cddccccccc",
    ".cccccccc.",
    "aaaaaaaaaa",
    "eeeeeeeeee",
    "aaaaaaaaaa",
    "eeeeeeeeee",
    ".ffffffff.",
    ".fff..fff.",
    ".fff..fff.",
};


//lil walking animation for both player and pirate

const char* playerWalk1[14] = {
    ".abbbbbbb.",
    "abbbbbbbbb",
    "cdddeddedd",
    "cdddeddedd",
    "cddddddddd",
    ".ccdededd.",
    "...cded...",
    "dffffddffd",
    "dffffddffd",
    "dffffddffd",
    ".ffffddff.",
    ".aggg.agg.",
    ".aggg.agg.",
    "......agg.",
};

const char* playerWalk2[14] = {
    ".abbbbbbb.",
    "abbbbbbbbb",
    "cdddeddedd",
    "cdddeddedd",
    "cddddddddd",
    ".ccdededd.",
    "...cded...",
    "dffffddffd",
    "dffffddffd",
    "dffffddffd",
    ".ffffddff.",
    ".aggg.agg.",
    ".aggg.agg.",
    ".aggg.....",
};

//YAAAAAAAAAAAAAAAAAAAAAAAAAAARRRRRRRRRRRRRRRRRRRRRR
const char* pirateWalk1[14] = {
    ".aaabaaab.",
    "abaaaaaaaa",
    "cccdddcbbb",
    "cccdddcbbd",
    "cccdddcbbb",
    "cddccccccc",
    ".cccccccc.",
    "aaaaaaaaaa",
    "eeeeeeeeee",
    "aaaaaaaaaa",
    "eeeeeeeeee",
    ".ffffffff.",
    ".fff..fff.",
    "......fff.",
};

const char* pirateWalk2[14] = {
    ".aaabaaab.",
    "abaaaaaaaa",
    "cccdddcbbb",
    "cccdddcbbd",
    "cccdddcbbb",
    "cddccccccc",
    ".cccccccc.",
    "aaaaaaaaaa",
    "eeeeeeeeee",
    "aaaaaaaaaa",
    "eeeeeeeeee",
    ".ffffffff.",
    ".fff..fff.",
    ".fff......",
};