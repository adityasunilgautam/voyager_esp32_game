#THE VOYAGE!!

this is a game which runs natively on the ESP32 with a 1.8 inch display and buttons. Basically a mario and space shooter rip off but i made it in my way.

PARTS-
esp32 dev board
a 160 x 128 diplay 1.8 inch st7735 tft screen
3 breadboards and some jumper wires

WIRING

SCREEN------------ESP32
CS------------5
A0/DC------------2
RESET------------4
SDA------------23
SCK------------18
VCC and LED------------3v3
GND------------GND


BUTTON------------ESP32
up------------32
down------------33
left------------25
right------------26
a------------27
start------------21
(NOTE THAT OTHER LEG GOES TO GROUND)


WHERE CAN YOU TEST THIS OUT?
1) watch the video in the "playable demo" links
2) install vs code (WITH THE PLATFORMIO EXTENSION), download this repo, plug in the esp32, tft diplay and buttons and click upload

MORE INFO-

something that im proud of is the converter files. take any image, put it inside the convert.py 's intergrated terminal and you'll get A TILEMAP. it's better with a tile map. 
one pixel in the drawing is equal to one tile in the game. I made the levels in the same way.
there are other stuff like that i didn't use any game engine and THAT THERE IS NO FLICKER INSIDE TS. you'll find more shi as ya read the code.

additional information-
O great gods of hack club's voyage, the fates have cursed me with exams. Bless this mortal with two more moons and I shall return from battle, textbook in hand, to finish my quest.