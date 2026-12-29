from PIL import Image,ImageDraw,ImageFont,ImageOps
from pathlib import Path
from functools import lru_cache
base=Path(__file__).resolve().parent
pets=['golden-photo','samoyed-photo','westie-photo']
@lru_cache(None)
def get(id,pose,size):
 im=Image.open(base/'packs'/id/(pose+'.png')).convert('RGBA')
 return im.resize((size,size),Image.Resampling.LANCZOS)
def scene(i):
 frame=Image.new('RGB',(900,286),'#f1e5d4')
 d=ImageDraw.Draw(frame)
 for j,id in enumerate(pets):
  x=j*300
  d.rectangle((x,0,x+299,286),fill=['#f4e5ce','#c8dce5','#d2dfce'][j])
  a=x+150
  if i<23: pose='poses/dialogue/hello'
  elif i<40:pose='poses/resting/'+['sit','look','tilt'][j]
  elif i<64:
   pose='animations/walk/walk_%02d'%((i-40)%12+1)
   a+=round((i-51.5)*2.8)
  elif i<82:pose='poses/resting/'+['nap','lie','lie'][j]
  elif i<97:pose='poses/held/pickup'
  else:pose='poses/transition/curious'
  w=258
  sprite=get(id,pose,w)
  b=sprite.getbbox()
  r=int((b[2]-b[0])*.48)
  held=82<=i<97
  if held:r//=2
  d.ellipse((a-r,243,a+r,255),fill=['#dfccaf','#afc9d4','#b8cdb6'][j])
  frame.paste(sprite,(a-w//2,-31 if held else -7),sprite)
 return frame
def run():
 frames=[scene(i) for i in range(114)]
 frames[0].save(base/'preview.png')
 palette=Image.new('RGB',(900,286*6))
 for j,k in enumerate([0,25,43,71,83,102]):palette.paste(frames[k],(0,286*j))
 palette=palette.quantize(colors=256)
 frames=[im.quantize(palette=palette,dither=Image.Dither.NONE) for im in frames]
 frames[0].save(base/'preview.gif',save_all=True,append_images=frames[1:],duration=80,loop=0,optimize=False,disposal=1)
if __name__=='__main__':run()
