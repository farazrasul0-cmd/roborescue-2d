"""Generate original Phase 4.1 laboratory PNG artwork. Requires Pillow for authoring only."""
from PIL import Image, ImageDraw, ImageFilter
from pathlib import Path
import random

ROOT = Path(__file__).resolve().parents[1] / 'assets'
R = random.Random(4101)

def save(img, name):
    path = ROOT / name
    path.parent.mkdir(parents=True, exist_ok=True)
    img.save(path, optimize=True)

def body(draw, x, y, pose=0, scheme='player'):
    steel = '#aab4b9' if scheme == 'player' else '#818e92'
    highlight = '#e3e9e4' if scheme == 'player' else '#c6d1c5'
    shadow = '#202a32'
    trim = '#66747d'
    accent = '#ba3b45' if scheme != 'rescue' else '#60b3a0'
    if scheme == 'enemy': accent = '#d44b4e'
    # Rear limbs, joints and articulated feet; pose affects limbs only.
    swing = [-7, 7, 0, 0, 0, 3, -3, 0, 0, 0][pose % 10]
    draw.polygon([(x+30,y+83),(x+44,y+83),(x+42+swing,y+108),(x+34+swing,y+111),(x+26,y+99)], fill=shadow)
    draw.polygon([(x+54,y+83),(x+68,y+83),(x+68-swing,y+108),(x+57-swing,y+111),(x+51,y+99)], fill=shadow)
    for bx in (30+swing, 57-swing):
        draw.rounded_rectangle((x+bx,y+103,x+bx+15,y+111),radius=3,fill=trim,outline='#11191f',width=2)
        draw.line((x+bx+3,y+105,x+bx+12,y+105),fill=highlight,width=1)
    draw.ellipse((x+23,y+52,x+39,y+72),fill=trim,outline=shadow,width=3)
    draw.ellipse((x+58,y+52,x+74,y+72),fill=trim,outline=shadow,width=3)
    draw.polygon([(x+26,y+62),(x+37,y+60),(x+32-swing//2,y+91),(x+24-swing//2,y+92),(x+21,y+83)],fill=steel)
    draw.polygon([(x+65,y+60),(x+74,y+63),(x+77+swing//2,y+84),(x+71+swing//2,y+92),(x+63,y+89)],fill=steel)
    for bx in (26-swing//2,68+swing//2):
        draw.line((x+bx,y+70,x+bx+3,y+81),fill='#26343b',width=3)
    # Core armour has layered hard-surface plates with crimson rescue insignia.
    draw.polygon([(x+35,y+45),(x+62,y+45),(x+72,y+59),(x+65,y+86),(x+32,y+86),(x+25,y+59)],fill=shadow,outline='#11171c')
    draw.polygon([(x+35,y+49),(x+62,y+49),(x+68,y+59),(x+62,y+78),(x+38,y+78),(x+30,y+60)],fill=steel)
    draw.polygon([(x+36,y+51),(x+62,y+51),(x+57,y+57),(x+40,y+57)],fill=highlight)
    draw.polygon([(x+39,y+63),(x+60,y+63),(x+56,y+75),(x+43,y+75)],fill='#36454e')
    draw.line((x+40,y+62,x+58,y+62),fill=accent,width=3)
    draw.polygon([(x+45,y+67),(x+53,y+67),(x+50,y+73)],fill=accent)
    for bx in (35,61):
        draw.ellipse((x+bx-2,y+77,x+bx+3,y+82),fill='#152129',outline=trim)
    # Sensor visor deliberately narrow rather than oversized cartoon eyes.
    draw.polygon([(x+36,y+20),(x+61,y+20),(x+70,y+29),(x+68,y+45),(x+60,y+49),(x+35,y+49),(x+28,y+43),(x+28,y+30)],fill=steel,outline='#151d23')
    draw.polygon([(x+36,y+23),(x+60,y+23),(x+66,y+29),(x+32,y+29)],fill=highlight)
    draw.polygon([(x+32,y+33),(x+64,y+33),(x+61,y+40),(x+35,y+40)],fill='#15232a')
    draw.line((x+38,y+36,x+59,y+36),fill=accent,width=3)
    draw.line((x+44,y+45,x+54,y+45),fill='#59676d',width=2)
    draw.rectangle((x+47,y+17,x+52,y+20),fill=trim)
    if pose == 8: # damage indication
        draw.line((x+30,y+28,x+66,y+45),fill='#ff9e8f',width=3)
    if pose == 7: # rescue interaction arm extension
        draw.line((x+67,y+60,x+87,y+53),fill=highlight,width=7)

def actor(sheet, scheme):
    for frame in range(10 if scheme == 'player' else 2):
        im=Image.new('RGBA',(96,128),(0,0,0,0));d=ImageDraw.Draw(im)
        body(d,0,0,frame,scheme)
        if scheme == 'player' and frame == 9:
            d.line((35,36,61,36),fill='#52232b',width=3)
        sheet.paste(im,(frame*96,0))
    return sheet
save(actor(Image.new('RGBA',(960,128)),'player'),'sprites/player/rescue_unit.png')
save(actor(Image.new('RGBA',(192,128)),'rescue'),'sprites/rescue/survivor.png')
save(actor(Image.new('RGBA',(192,128)),'enemy'),'sprites/enemies/sentry.png')

# Readable props, with transparent margins. Render dimensions do not define collision.
props=Image.new('RGBA',(320,128));d=ImageDraw.Draw(props)
d.ellipse((18,38,78,98),fill='#214045',outline='#68b6ad',width=4)
d.polygon([(48,36),(68,65),(48,99),(27,65)],fill='#c5d4b5',outline='#5fbcad')
d.line((48,42,48,92),fill='#f4dfa6',width=5)
d.polygon([(105,35),(137,35),(151,99),(92,99)],fill='#51383b',outline='#e09048')
d.polygon([(120,48),(129,80),(109,80)],fill='#e3af68')
for off,fill in ((160,'#7a3b43'),(240,'#487d72')):
    d.rounded_rectangle((off+12,12,off+68,123),radius=7,fill='#29343b',outline='#a1a9a7',width=4)
    d.rounded_rectangle((off+20,28,off+60,112),radius=3,fill=fill,outline='#172027',width=3)
    d.rectangle((off+24,19,off+56,22),fill='#d65b53')
    for q in range(3): d.line((off+24,94+q*5,off+56,94+q*5),fill='#1d2b30',width=2)
save(props,'sprites/objects/mission_objects.png')

# Eight tile variants: steel top/wall/edge, support, grated surface and warning plates.
tiles=Image.new('RGBA',(256,32));d=ImageDraw.Draw(tiles)
for i in range(8):
    x=i*32
    base=['#58666c','#414d54','#59676b','#39464d','#566369','#455157','#535d62','#695956'][i]
    d.rectangle((x,0,x+31,31),fill=base)
    d.rectangle((x+2,2,x+29,29),outline='#263139',width=2)
    d.line((x+2,5,x+29,5),fill='#a9b4ad',width=3)
    d.line((x+4,8,x+26,8),fill='#778785',width=1)
    d.line((x+4,23,x+27,23),fill='#1e2b32',width=2)
    for bx in (6,25):
        d.ellipse((x+bx-2,12,x+bx+2,16),fill='#1b292d',outline='#8a9c98')
    for j in range(12):
        px=R.randrange(5,28);py=R.randrange(10,30)
        d.point((x+px,py),fill=R.choice(['#6c7779','#34424a','#8a8d82']))
    if i in (2,5,7):
        for q in range(0,32,8):d.polygon((x+q,2,x+q+4,2,x+q+8,8,x+q+4,8),fill='#aa7049')
save(tiles,'tilesets/laboratory_steel.png')

# Three authored transparent layers, each broader than the world view.
for layer in ('far','middle','near'):
    im=Image.new('RGBA',(1600,720));d=ImageDraw.Draw(im)
    if layer=='far':
        for x in range(0,1600,170):
            d.rectangle((x+30,120,x+128,710),fill=(23,32,40,78))
            d.ellipse((x,102,x+160,205),outline=(133,148,155,82),width=8)
            d.line((x+42,190,x+42,650),fill=(146,160,169,60),width=4)
    elif layer=='middle':
        for x in range(0,1600,310):
            d.rounded_rectangle((x+65,205,x+188,620),radius=12,fill=(35,48,55,155),outline=(120,136,138,100),width=5)
            d.rectangle((x+78,237,x+175,322),fill=(28,56,63,130),outline=(164,185,179,110),width=3)
            for y in (251,272,295):d.line((x+90,y,x+164,y),fill=(163,100,82,120),width=3)
            d.line((x+105,335,x+105,565),fill=(111,126,131,95),width=8)
            d.ellipse((x+91,436,x+125,470),outline=(166,182,180,110),width=6)
    else:
        for x in range(0,1600,390):
            d.line((x+15,0,x+15,720),fill=(18,26,32,90),width=22)
            d.line((x+20,0,x+20,720),fill=(129,143,144,85),width=4)
            for y in (190,405,590):
                d.rectangle((x+6,y,x+33,y+10),fill=(149,72,67,150))
            d.arc((x+22,28,x+238,224),180,350,fill=(116,135,136,125),width=12)
    save(im,f'backgrounds/laboratory_{layer}.png')

# Small glows can be rendered as preloaded additive sprites.
glow=Image.new('RGBA',(128,128));p=glow.load()
for y in range(128):
    for x in range(128):
        r=((x-63.5)**2+(y-63.5)**2)**0.5/64
        a=int(max(0,(1-r)**2)*85)
        p[x,y]=(205,77,70,a)
save(glow,'effects/emergency_glow.png')
print('Generated original laboratory visual slice assets')
