#like the converter, this one converts drawing into images, SO DONT TOUCH THIS AS WELL
import sys
from PIL import Image

TILES = {
    (0, 255, 0): "#", #geen for ground
    (255, 255, 0): "=", #ellow for platform
    (255, 0, 0): "P", #red for pirate
    (0, 0, 255): "F", #glue for flag
}

def find_tiles(r, g, b):
    for color in TILES: #try every color in the list at a time
        cr, cg, cb = color #rgb split 

        if abs(r - cr) + abs(g - cg) + abs(b - cb) < 30:
            return TILES[color]

    return "?" #for tha tcolor which isn't in list
img = Image.open(sys.argv[1]).convert("RGBA")
for y in range(img.height):
    row = ""
    for x in range(img.width):
        r, g, b, a = img.getpixel((x,y))
        if a < 128:
            row += "."  #trans
        else:
            row += find_tiles(r, g, b)  #find em letters for em colors
    print(f'      "{row}",')