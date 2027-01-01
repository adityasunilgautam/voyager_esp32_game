##THE VOYAGE!!

this is a game which runs natively on the ESP32 with a 1.8 inch display and buttons, made in C++. Basically a mario and space shooter rip off but i made it in my way. I've added a short story where some EVIL and SCARY pirates have stolen yer loot and ya gotta go and fetch it back! It has 4 levels in total. Level 1 and 3 is the mario clone, level 2 is the space shooter (but you're on a ship) and level 4 is the boss fight (which is easier than level 2). The gameplay is busted, where some parts are easy and other parts is stupid because of them stupid ahh controller. Oh yeah i did make a controller as well, EXCEPT IT'S ASS!

##PLAYABLE DEMO-

##PARTS-
esp32 dev board
a 160 x 128 diplay 1.8 inch st7735 tft screen
3 breadboards and some jumper wires

##PICTURES-
![alt text](image.png)
![alt text](image-1.png)
![alt text](image-2.png)
![alt text](image-3.png)

##WIRING-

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


##HOW I MADE IT!!
I wanted to make a game similar to how game developers back in the NES era made games-
1) No game engine (I don't think a game engine specifically for the esp32 exists), everything was made in C++ (Hackatime for some reason says that i used objective-C as well but im thinking it got confused because of the .h files)
2) Tile Mapping! Whatever I drew got turned into bunch of special characters and letters in a .txt file! Learning python in 12th grade was useful after all. Same goes for the level.py, which turns a drawing into a whole level, like that one mobile game "Adventure time; game wizard"
3) Flicker! I made a hidden page called frame. Everything that was drawn on ts gets erased and redrawn on the hidden page. The finished copy or page gets sent to the screen

##WHERE CAN YOU TEST THIS OUT?
1) watch the video in the "playable demo" links
2) install vs code (WITH THE PLATFORMIO EXTENSION), download this repo, plug in the esp32, tft diplay and buttons and click upload


##AI DISCLOSURE!!!!!
1) Ever since Claude came out, I've used it to learn C++. I learned C++ from tutorials and Claude. (I don't know if thaat is allowed or not so I've js typed it out here)
2) There were some errors for which I used Claude to help me out

##CREDITS!!
1) adafruit gfx and adafruit ST7735 libs 
2) piskel (for art)
3) PlatformIO (building and uploading)


##LIMITATIONS AND FUTURE PLANS!
1) no sound yet
2) will want to turn this into a proper handheld console soom

##additional information-
O great gods of hack club's voyage, the fates have cursed me with exams. Bless this mortal with two more moons and I shall return from battle, textbook in hand to finish my quest.