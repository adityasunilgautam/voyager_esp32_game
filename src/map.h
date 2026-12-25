#pragma once  //so that it can't be loaded in twice

//this is for tile settings
const int TILE = 16;  //a tile is 16 by 16 pixels square
const int ROWS = 8; // cuz 8 x 16 = 12 is 128, which is the screen height 
const int COLS = 30; // cuz 10 x 16 = 160, which is the screen length

//to the reviewer, this tells ya what each stands for-
// '.' = sky or air or empty
// '#' = the ground
//'='  = platforms that are NOT the ground


//HERE IS LEVEL ONE!!!!!!

const char* map1[ROWS] = {
    "..............................", // we added 10 of them cuz thats the colloms
    "..............................",
    "...................===........",
    ".............===..............",
    ".......===....................", //this one is row 4, we gonna add a platform here, which is NOT THE DAMN GROUND
    "..............................",
    "####..########################", //holes
    "####..########################"  //more holes
};