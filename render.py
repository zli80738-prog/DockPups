"""Generate photographic pet sprites from isolated dog photographs.
See PHOTOS.txt for author, source, license and changes for each layer.
"""
from pathlib import Path
import math, json
from PIL import ImageChops, Image, ImageDraw, ImageFilter, ImageOps, ImageEnhance
ROOT=Path(__file__).resolve().parent
L=ROOT/'layers'
OUT=ROOT/'packs'
S=768
R=Image.Resampling.LANCZOS
PETS=('golden-photo','samoyed-photo','westie-photo')
NAMES=('麦芽 · 小金毛','雪球 · 萨摩耶','米粒 · 西高地')
# Each polygon encloses a limb in its original pose. The first two coordinates
# in each tuple are the shoulder or hip joint and the next pair is the paw.
RIG=[
 [ 'gol073', True,
   [(181,224,148,348,[(140,214),(208,223),(218,252),(187,358),(102,361),(106,264),(147,250)]),
    (363,235,378,339,[(324,218),(406,215),(420,350),(343,349),(344,330),(371,308),(351,281),(330,267)])],
   [(316,258),(343,274),(363,288),(363,296),(343,301),(338,324),(306,324)],
   (355,150,[(346,110),(381,22),(452,14),(462,153),(399,157),(381,151),(373,180),(349,165)]), 18, 9],
 [ 'sam001',False,
   [(240,294,256,442,[(193,259),(274,267),(305,340),(302,460),(170,460),(197,341)]),
    (85,223,51,393,[(15,214),(91,224),(132,265),(112,360),(96,410),(5,410),(1,267)])],
   [(129,281),(174,307),(197,337),(191,361),(131,365)],
   (122,136,[(60,108),(67,10),(218,1),(256,84),(201,137),(112,155)]), 18, 9],
 [ 'wes008',True,
   [(187,251,154,371,[(145,236),(217,248),(225,290),(208,390),(115,390),(115,345),(139,340),(151,310),(147,284)]),
    (367,242,421,351,[(347,225),(411,219),(477,356),(405,374),(393,343),(403,309),(357,286),(345,266)])],
   [(94,267),(137,265),(147,277),(124,349),(100,345),(115,390),(333,390),(333,278),(364,282),(394,302),(391,336),(96,370)],
   (360,163,[(350,144),(400,54),(468,44),(451,114),(391,139),(380,175),(361,181)]), 16, 8]]
def photo(id):
 return Image.open(L/(id+'.png')).convert('RGBA')
def polygon(size,points,soft=0):
 mask=Image.new('L',size);ImageDraw.Draw(mask).polygon(points,255)
 return mask.filter(ImageFilter.GaussianBlur(soft)) if soft else mask
def remove(a,points):
 a.putalpha(ImageChops.subtract(a.getchannel("A"),polygon(a.size,points,.75)))
def piece(a,points):
 from PIL import ImageChops
 r=a.copy()
 alpha=ImageChops.multiply(r.getchannel('A'),polygon(a.size,points,1.05))
 r.putalpha(alpha)
 return r
def fit(img,dim,max_w=None,baseline=S-10):
 img=img.crop(img.getbbox())
 k=min(dim/max(img.size),(max_w or dim)/img.width)
 im=img.resize((round(img.width*k),round(img.height*k)),R)
 box=Image.new('RGBA',(S,S));box.alpha_composite(im,((S-im.width)//2,baseline-im.height))
 return box
def stride(index):
 source,flip,limbs,hidden,tail,travel,lift=RIG[index]
 im=photo(source)
 torso=im.copy()
 if index==2:
  remove(torso,[(90,269),(125,264),(139,269),(142,305),(127,347),(100,350)])
  remove(torso,[(330,273),(355,275),(398,303),(395,325),(330,338)])
 else: remove(torso,hidden)
 # For the Samoyed the far foreleg is visible in the original frame.
 if index==1:
  extra=(367,300,385,432,[(305,262),(397,258),(440,312),(444,451),(310,459),(315,355)])
 else:extra=None
 joints=[]
 for j,(cx,cy,fx,fy,pts) in enumerate(limbs+([extra] if extra else [])):
  leg=piece(im,pts)
  if index==0 and j==1:remove(leg,hidden)
  if index==2 and j==0:remove(leg,[(89,272),(143,275),(137,334),(112,350)])
  if index==2 and j==1:remove(leg,[(321,268),(397,304),(385,332),(320,331)])
  joints.append((cx,cy,fx,fy,leg))
  mask=polygon(im.size,pts).filter(ImageFilter.MaxFilter(5)).filter(ImageFilter.GaussianBlur(2))
  ImageDraw.Draw(mask).rectangle((0,0,im.width,cy+31),0)
  mask=mask.filter(ImageFilter.GaussianBlur(3))
  torso.putalpha(ImageChops.multiply(torso.getchannel('A'),ImageOps.invert(mask)))
 tx,ty,tp=tail
 plume=piece(im,tp)
 tmask=polygon(im.size,tp,1)
 ImageDraw.Draw(tmask).rectangle((0,ty-24,im.width,im.height),0)
 if index!=1:torso.putalpha(ImageChops.multiply(torso.getchannel('A'),ImageOps.invert(tmask)))
 else:
  tailmask=polygon(im.size,[(0,0),(211,0),(218,52),(169,88),(96,98),(0,68)],10)
  torso.putalpha(ImageChops.multiply(torso.getchannel('A'),ImageOps.invert(tailmask)))
 pad=74
 canv=(im.width+2*pad,im.height+2*pad)
 def layer(src):
  p=Image.new('RGBA',canv);p.alpha_composite(src,(pad,pad));return p
 frames=[]
 for i in range(12):
  t=i/12
  dog=Image.new('RGBA',canv)
  def paw(j,phase,far):
   cx,cy,fx,fy,leg=joints[j]
   ang=math.degrees(math.asin(travel*(1 if not flip else -1)*math.cos(phase*math.tau)/(fy-cy)))
   swing=max(0,-math.sin(phase*math.tau))
   delta_y=round((fx-cx)*math.sin(math.radians(ang))+(fy-cy)*(1-math.cos(math.radians(ang)))-lift*swing)
   part=layer(leg).rotate(ang,resample=Image.Resampling.BICUBIC,center=(cx+pad,cy+pad))
   if far:
    part=ImageEnhance.Brightness(part).enhance(.86)
    offset=[[(-13,-6),(-22,-8)],[(0,0),(73,-33)], [(-19,-10),(-45,-14)]][index][min(j,1)]
    if j==2:offset=(0,0)
    dog.alpha_composite(part,(offset[0],delta_y+offset[1]))
   else:dog.alpha_composite(part,(0,delta_y))
  paw(2 if extra else 0,t+.5,True)
  paw(1,t+.10,True)
  dog.alpha_composite(layer(plume).rotate((4 if index==1 else 10)*math.sin(math.tau*t),resample=Image.Resampling.BICUBIC,center=(tx+pad,ty+pad)))
  dog.alpha_composite(layer(torso))
  paw(0,t,False);paw(1,t+.60,False)
  if flip:dog=ImageOps.mirror(dog)
  frames.append(dog)
 left=min(f.getbbox()[0] for f in frames)
 right=max(f.getbbox()[2] for f in frames)
 k=min(.85*S/(right-left),.79*S/max(f.getbbox()[3]-f.getbbox()[1] for f in frames))
 for i,f in enumerate(frames):
  img=f.crop((left,0,right,f.getbbox()[3]))
  img=img.resize((round(img.width*k),round(img.height*k)),R)
  res=Image.new('RGBA',(S,S))
  res.alpha_composite(img,((S-img.width)//2,S-10-img.height))
  yield res
def icon(dog,i,empty):
 c=Image.new('RGBA',(1024,1024))
 d=ImageDraw.Draw(c)
 colors=['#ab704d','#688a90','#72816f']
 d.rounded_rectangle((40,40,984,984),radius=215,fill=colors[i])
 d.rounded_rectangle((66,66,958,958),radius=198,outline='#ffffff70',width=3)
 if not empty:
  a=dog.crop(dog.getbbox());a.thumbnail((815,815),R)
  c.alpha_composite(a,((1024-a.width)//2,512-a.height//2))
 else:
  d.ellipse((239,413,785,611),fill='#ffffff2a')
 return c
def main():
 cfg=json.loads((ROOT/'poses.json').read_text('utf-8'))
 for i,id in enumerate(PETS):
  pack=OUT/id
  pack.mkdir(parents=True,exist_ok=True)
  # Keep the attribution next to each pack, even on a clean checkout.
  intro,*entries=(ROOT/'PHOTOS.txt').read_text('utf8').split('\n\n')
  credit=next((e for e in entries if e.strip()==id),None)
  if credit is None:
   raise ValueError('No photo credits for '+id)
  pos=entries.index(credit)
  stop=next((j for j in range(pos+1,len(entries)) if entries[j].strip() in PETS),len(entries))
  text='\n\n'.join([intro]+entries[pos:stop]).rstrip('\n')+'\n'
  (pack/'PHOTOS.txt').write_text(text,'utf8')
  def save(f,im):
   path=pack/(f+'.png');path.parent.mkdir(exist_ok=True,parents=True);im.save(path,compress_level=4)
  for rel,(n,k,r) in cfg[id].items():
   im=photo(n)
   if r: im=im.rotate(r,resample=Image.Resampling.BICUBIC,expand=True)
   save('poses/'+rel,fit(im,int(S*k)))
  for idx,frame in enumerate(stride(i)):
   save('animations/walk/walk_%02d'%(idx+1),frame)
  for variant in ['sleep','empty']:
   img=Image.open(pack/'poses/dialogue/hello.png')
   save('app_icons/icon_'+variant,icon(img,i,variant=='empty'))
  m=dict(id=id,name=NAMES[i],author='DockPups / photo credits in PHOTOS.txt',canvas_width=S,canvas_height=S,
    default_anchor={'x':.5,'y':.98},poses={a:'poses/'+a for a in ['resting','held','dialogue','transition']},
    animations={'walk':dict(fps=12,stride_length=[122,109,105][i],frames=[])},
    app_icons={'sleep':'app_icons/icon_sleep.png','empty':'app_icons/icon_empty.png'})
  (pack/'manifest.json').write_text(json.dumps(m,ensure_ascii=False,indent=2),'utf8')
if __name__=='__main__':main()
