#pragma once 

//my ship
uint16_t shipColors[] = {0x38A0, 0x6227, 0X72A8, 0x7BEF, 0xFFFF, 0x49A5, 0x61A3, 0xDC2A};
const char* shipPic[24] = {
     ".......aa.......",
    "......abba......",
    ".....abcbba.....",
    "....abbcbcba....",
    "...abcbcbcbba...",
    "..abbcbcbcbcba..",
    ".abcbcbcbcbcbba.",
    ".abcbcbcbcbcbca.",
    ".abcbcbcbcbcbca.",
    ".abcbcbcbcbcbca.",
    "dddddddddddddddd",
    "eeeeeeebbeeeeeee",
    "eeeeeeebbeeeeeee",
    "eeeeeeeeeeeeeeee",
    ".abcbcbcbcbcbca.",
    ".abcbcbffcbcbca.",
    ".abcbcbffcbcbca.",
    ".affaaaaaaaaffa.",
    ".acbcbgggbcbcba.",
    ".abcbcbhbcbcbca.",
    ".acbcbcbcbcbcba.",
    "..acbcbcbcbcba..",
    "...acbcbcbcba...",
    "....aaaaaaaa....",
};

//ballsssssss
uint16_t ballColors[] = {0xE800, 0xD409};
const char* ballPic[4] = {
    "aaaa",
    "aaaa",
    "baab",
    "bbbb",
};


//enemy shit
uint16_t enemyColours[] = { 0x39E7, 0x52AA, 0xAD75, 0x7BEF, 0xFFFF, 0X6227, 0x0000};
const char* enemyPic[24] = {
    "..aaaaaaaaaaaa..",
    ".abbbbbbbbbbbba.",
    ".acbbbadadbbbca.",
    ".abbbbdadabbbba.",
    ".acbbbadadbbbca.",
    "babbbbdadabbbba.",
    "eebbbbadadbbbbee",
    ".feeeeeeeeeeeef.",
    ".affffffffffffa.",
    ".abffffffffffba.",
    ".abbbbbeebbbbba.",
    ".abbbbbeebbbbba.",
    ".agbbbbeebbbbga.",
    ".abbbbbeebbbbba.",
    ".agbbbbeebbbbga.",
    ".abbbbbeebbbbba.",
    ".abbbbbeebbbbba.",
    ".abbbbbeebbbbba.",
    "..abhbbeebbhba..",
    "...ahbbeebbha...",
    "....hbbeebbh....",
    "....habeebah....",
    "....h.aeea.h....",
    ".......aa.......",
};

//rocks
uint16_t rockColors[] = {0x0000, 0x39E7, 0x52AA, 0x7BEF, 0x8C71, 0xAD75};
const char* rockPic[16] = {
    "....aaaaaaaa....",
    "...aabbbbbbaa...",
    "..aabccccccbba..",
    ".aabcddddddccba.",
    ".abcdeeeeeedcbaa",
    ".abcdefffffedcba",
    ".abcdefffffedcba",
    ".abcdefffffedcba",
    ".abcdefffffedcba",
    ".abcdefffffedcba",
    "..abcdeeeeedcbaa",
    "..abcddddddcbaa.",
    "..abcccccccbaa..",
    "...abbbbbbbaa...",
    "...aaaaaaaaa....",
    "................",
};

//boom
uint16_t boom1Colors[] = {0xE800, 0x409, 0xED60, 0xEEC0};
const char* boom1Pic[16] = {
    "................",
    "................",
    "................",
    "........aa......",
    "......aaaaa.....",
    "......abbbaa....",
    "....aaabccbaa...",
    "....abbbcdcba...",
    "...aabccddcba...",
    "...abccdddcbaa..",
    "....abbcccbbbaa.",
    ".....aabbbaaaaa.",
    "......aaaaa.....",
    "................",
    "................",
    "................",
};
uint16_t boom2Color[] = {0xE800, 0xD409, 0xED60, 0xEEC0};
const char* boom2Pic[16] = {
    "....aaaaaa......",
    "..aaabbbbbaa....",
    ".aabbcccccbaaa..",
    ".abccccccccbbba.",
    "abcccdddddcccbaa",
    "abccdddddddcccba",
    "abccddddddddccba",
    "abccddddddddccba",
    "abccddddddddccba",
    "abccdddddddccbaa",
    "aabccdddddcccba.",
    ".aabcccddcccbaa.",
    "..abbcccccbbba..",
    "..aaabbccbaaaa..",
    "....aaabbaa.....",
    "......aaaa......",
};

//pirates gonna use yer balls but it'll be black

uint16_t enemyBallColors[] = {0x0000, 0x39E7};



//ugly looking boss ship
uint16_t bossColors[] = {0x6800, 0x5800, 0xB000, 0xFFFF, 0x4800, 0x9000, 0x0000, 0x4208};
const char* bossPic[45] = {
    ".....aaaaaaaaaaaaaaaaaaaaaa.....",
    "....abbbccaaaaccccaaaaccbbba....",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "d..abbbbccaaaaccccaaaaccbbbba..d",
    "ed.affffggffffggggffffggffffa.de",
    "eedaffffggffffggggffffggffffadee",
    "eeeddddddddddddddddddddddddddeee",
    "eeeeeeeeeeeeeebbbbeeeeedeeeeeeee",
    ".eeeeeeeeeeeeebbbbeeeddeeeeeeee.",
    "..eeeeeeeeeeeebbbbeedeeeeeeeee..",
    "...eeeeeeeeeeebbbbddeeeeeeeee...",
    "...aeeeeeeeeeeeeedeeeeeeeeeea...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbbba...",
    "...abbbbccaaaaccccaaaaccbbffa...",
    "...ahibbccaaaaccccaaaaccbfiha...",
    "...ahibbccaaaaccccaaaaccbfiha...",
    "....hibbccaaaaccccaaaaccbfih....",
    "....hibbccaaaaccccaaaaccbfih....",
    "....hiabccaaaaccccaaaacgfaih....",
    "....hi.achiaaaccccaaaihga.ih....",
    "....hi..ahiaaaccccaaaiha..ih....",
    "....hi...hiaaacihcaafih...ih....",
    "....hi...hiaaacihcaffih...ih....",
    ".........hiaaacihcffaih.........",
    ".........hi.aacihgfa.ih.........",
    ".........hi..acihga..ih.........",
    ".........hi...aiha...ih.........",
    "...............ih...............",
    "...............ih...............",
    "...............ih...............",
    "...............ih...............",
    "...............ih...............",
};