#im NOT gonna type every damn pixel with hand!!!!
#this thing will help my fingers 

import sys
from PIL import Image

LETTERS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
img = Image.open(sys.argv[1]).convert("RGBA")
colors = []   #colors goes here
rows = []  #the finished rwo of letteers goes here

for y in range(img.height):
    row = ""
    for x in range (img.width):
        r,g,b, a = img.getpixel((x, y))
        if a < 128:   #THIS IS FOR TRANSPARENT IMAGE PIXELS
            row += "."
            continue

        #same color?
        found = -1
        for i in range(len(colors)):
            cr, cg, cb = colors[i]
            if abs(r - cr) + abs(g - cg) + abs(b - cb) < 12:
                found = i
                break
        
        if found == -1:
            colors.append((r, g, b))
            found = len(colors) - 1
            if found >= len(LETTERS):
                sys.exit("TOO MANY COLOURS VRO USE LES THAN 52!")
        row += LETTERS[found]
    rows.append(row)

#print the colros squeezed inot screens format

for i in range(len(colors)):
    r, g, b = colors[i]
    number = (r >> 3) << 11 | (g >> 2) << 5 | (b >> 3)
    print (f" if (c  == '{LETTERS[i]}') return 0x{number:04x};")

print()

#paint deez nuts
for row in rows:
    print(f'   "{row}",')