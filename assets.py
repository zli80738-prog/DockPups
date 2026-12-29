from pathlib import Path
from PIL import Image,ImageDraw,ImageOps
import math,sys
here=Path(__file__).resolve().parent
out=here/'dogs.bin'
cartoon=Path(sys.argv[1])
real=Path(sys.argv[2])
def put(im):
 im=im.convert('RGBA').resize((224,224),Image.Resampling.LANCZOS).convert('RGBa')
 r,g,b,a=im.split()
 f.write(Image.merge('RGBA',(b,g,r,a)).tobytes())
with out.open('wb') as f:
 for i,p in enumerate(['golden','samoyed','golden-photo','samoyed-photo','westie-photo']):
  root=(cartoon if i<2 else real)/p
  poses=['dialogue/hello','held/hug','resting/smile','resting/sleep','transition/wink','transition/yawn','resting/watch'] if i<2 else ['dialogue/hello','held/pickup','transition/curious','resting/'+('nap' if i==2 else 'lie'),'resting/look','transition/curious','resting/'+('sit' if i==2 else 'lie')]
  for name in poses:put(Image.open(root/'poses'/(name+'.png')))
  for n in range(1,13):put(Image.open(root/'animations/walk'/('walk_%02d.png'%n)))
 for i in range(5):
  im=Image.new('RGBA',(224,224));d=ImageDraw.Draw(im)
  if i==0:
   d.polygon([(112+6.2*16*math.sin(t/100)**3,109-6.2*(13*math.cos(t/100)-5*math.cos(2*t/100)-2*math.cos(3*t/100)-math.cos(4*t/100))) for t in range(629)],fill='#fe505f',outline='white',width=9)
   d.ellipse((52,57,77,76),'#ffad9a')
  if i==1:
   d.ellipse((6,6,218,218),'#f37936','#773726',12)
   for y in [-95,138]:d.arc((24,y,200,y+178),0 if y<0 else 180,180 if y<0 else 360,'#fff6da',16)
   d.ellipse((66,88,95,106),'#ffbd67')
  if i==2:
   for c,p in [('#754124',0),('#f2b958',9)]:
    d.rectangle((37,77+p,191,147-p),c)
    for x in (48,176):
     for y in (77,147):d.ellipse((x-42+p,y-42+p,x+42-p,y+42-p),c)
   for x in (83,112,141):d.ellipse((x-6,106,x+6,118),'#ae631b')
   im=im.rotate(24)
  if i==3:
   for c,w in [('white',47),('#356384',26)]:d.line([(36,38),(180,38),(43,186),(192,186)],fill=c,width=w,joint='curve')
  if i==4:
   d.polygon([(112+math.sin(j*math.pi/5)*(108 if j%2==0 else 54),113-math.cos(j*math.pi/5)*(108 if j%2==0 else 54)) for j in range(10)],'#ffce3c','#c46e16',8)
  put(im)
assert out.stat().st_size==20070400
im=Image.open(cartoon/'golden/poses/dialogue/hello.png')
icon=Image.new('RGBA',im.size)
ImageDraw.Draw(icon).rounded_rectangle((36,36,988,988),radius=208,fill='#fff1cf')
face=im.crop(im.getbbox()).resize((858,778),Image.Resampling.LANCZOS)
icon.alpha_composite(face,(83,129))
icon.save(here/'dog.ico',sizes=[(16,16),(32,32),(48,48),(128,128),(256,256)])
icon.save(here/'dog.icns')
