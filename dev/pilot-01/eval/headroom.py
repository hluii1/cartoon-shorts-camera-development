import sys
from PIL import Image
for f in sys.argv[1:]:
    im=Image.open(f).convert('RGB').resize((540,960),Image.LANCZOS); px=im.load()
    top=None
    for y in range(960):
        if sum(1 for x in range(120,460) if 190<px[x,y][0]<235 and 95<px[x,y][1]<135 and 40<px[x,y][2]<80)>=8: top=y;break
    print(f.split('/')[-1], 'hair fill top row', top, '= %.1f%%'%(top/9.6))
