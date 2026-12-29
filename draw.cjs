// DockPups · Original artwork drawn in 256 design units at 4x resolution.
// Usage: node draw.cjs
const {createCanvas,Path2D} = require('@napi-rs/canvas')
const fs=require('node:fs'), path=require('node:path')
const out=path.join(__dirname,'packs')
let c,g,snow,ink,fur,light,shade,dark,cream,cloth,cloth2,edge
function group(x,y,r,scale,fn){
  g.save(); g.translate(x,y); g.rotate(r); g.scale(scale,scale); fn(); g.restore()
}
function shape(p,color,line=ink,w=3.6){
  if(typeof p==='string') p=new Path2D(p)
  if(color){g.fillStyle=color;g.fill(p)}
  if(line){g.lineWidth=w;g.strokeStyle=line;g.stroke(p)}
}
function dot(x,y,a,b,col,line=null,w=3.6,r=0){
  const p=new Path2D();p.ellipse(x,y,a,b,r,0,Math.PI*2);shape(p,col,line,w)
}
function stroke(p,line=ink,w=2.7){shape(p,null,line,w)}
function fill(p,col){shape(p,col,null)}
function grad(y1,y2,...cols){
  let a=g.createLinearGradient(0,y1,0,y2)
  cols.forEach((v,i)=>a.addColorStop(i/(cols.length-1),v));return a
}
function both(fn){for(let i of [-1,1]){g.save();g.scale(i,1);fn(i);g.restore()}}
function eye(x,y,mode,k=1){
  group(x,y,0,k,()=>{
    if(mode==='happy'||mode==='wink'){stroke('M-9 2 Q-1 -10 9 1',ink,4.5);return}
    if(mode==='sleep'||mode==='yawn'){stroke('M-9 -1 Q-1 7 9 -1',ink,3.8);return}
    dot(0,0,9.1,11.1,ink)
    dot(0,1,7,8.9,grad(-6,10,'#241821','#432834','#a8633b'))
    dot(-2.8,-4,3.5,3.5,'white');dot(3.4,4.5,1.55,1.55,'#fff9d8')
  })
}
function mouth(mode){
  if(mode==='yawn'){
    dot(0,11,10,13,'#763d37',ink,3);dot(0,17,6.6,5,'#ff8c89')
  }else{
    if(mode!=='sleep' && mode!=='quiet' && mode!=='held'){
      shape('M-10 6 Q-1 1 10 6 Q9 22 0 22 Q-9 22 -10 6Z','#803a38',ink,2.6)
      shape('M-7 10 Q0 8 7 10 L7 15 C7 25 -7 25 -7 15Z','#ff9397',ink,2.3)
      stroke('M0 11 L0 15','#db5c60',1.6)
    }
    shape('M-14 4 Q-10 12 0 4 Q9 12 14 4',cream,ink,2.8)
    stroke('M0 1 L0 5',ink,2.5)
  }
  shape('M-9 -4 C-10 -10 10 -10 9 -4 C8 1 3 4 0 4 C-3 4 -8 1 -9 -4Z','#392732',ink,1.8)
  dot(-2.2,-5.1,3.3,1.25,'#a58a82')
}
function dropEar(bounce){
  group(46,-31,bounce,1,()=>{
    shape('M-6 -2 C6 -14 23 -1 29 14 C36 30 43 57 25 65 Q11 73 4 60 L0 63 Q-12 50 -7 29 Q-4 12 -9 7',grad(-4,64,'#f2aa4e','#dc8434','#c7642b'))
    fill('M-1 13 C11 34 -7 53 14 59 Q7 49 15 42 Q16 61 30 55 Q26 67 12 64 Q-4 62 -1 13','#b95929')
    fill('M4 -1 Q20 -1 25 25 Q14 8 7 12Z','#ffc870')
    stroke('M21 53 Q28 51 28 41','#a44d27',2)
  })
}
function front(x,y,scale,tilt,mode){
  group(x,y,tilt,scale,()=>{
    if(snow)both(()=> {
      shape('M17 -36 Q30 -62 45 -67 Q56 -70 57 -31 L55 -12Z',light)
      fill('M33 -39 Q42 -57 49 -57 Q54 -50 51 -29Z','#ffa8a2')
    })
    let p=snow?
      'M-53 -18 Q-45 -44 -15 -48 Q-22 -52 -21 -55 Q-11 -55 -4 -52 Q2 -58 13 -56 L8 -50 Q45 -48 54 -16 L60 -21 L59 -6 Q66 -2 68 10 L63 9 Q67 14 68 21 L61 21 Q59 33 46 39 L50 42 Q36 49 22 46 Q-3 53 -26 46 Q-36 49 -50 41 L-45 39 Q-59 34 -62 23 L-68 24 L-63 10 L-69 11 Q-67 0 -58 -6 L-59 -20Z':
      'M-55 -10 Q-48 -44 -15 -48 L-20 -53 Q-9 -56 -2 -51 Q4 -58 15 -55 L9 -49 Q50 -47 55 -11 L60 11 Q64 38 34 43 Q0 54 -34 44 Q-63 38 -59 11Z'
    shape(p,grad(-50,47,light,fur,fur,shade))
    fill('M-51 15 Q-48 44 -14 38 Q7 34 24 40 Q44 41 53 18 Q50 44 25 43 Q0 51 -26 43 Q-51 40 -51 15',cream)
    if(!snow)both(i=>dropEar(mode==='held'?-.18:mode==='happy'?-.12:.05*i))
    both(i=>{
      dot(36,21,10,5,snow?'#ffbcbb':'#ffab77')
      for(let d of [-3,2])stroke('M'+(36+d)+' 19 l-2 4','#fff0cd',1.4)
      dot(23,-13,7,3.8,snow?'#ece4db':'#ffe6ab',null,0,.15)
      eye(26,5,mode==='wink'&&i===1?'open':mode)
    })
    dot(0,23,23,17,cream)
    dot(0,16,15,11,cream)
    group(0,19,0,1,()=>mouth(mode))
    if(!snow){dot(-28,-30,7,3.3,'#ffdf91',null,0,-.5);dot(-17,-35,3.4,2,'#ffdf91')}
  })
}
function band(x,y,k){
  group(x,y,0,k,()=>{
    shape('M-38 -9 Q0 -1 38 -9 L34 5 Q16 11 7 19 Q0 25 -7 19 Q-24 8 -36 7Z',cloth,ink,3.2)
    stroke('M-29 1 Q-10 3 0 12 Q10 4 28 1',cloth2,2.4)
    dot(0,16,7.4,7.4,'#ffbc41',ink,2.4);dot(-1,14,3.3,2.8,'#fff3a3')
  })
}
function paw(x,y,k=1,r=0,pads=false){
  group(x,y,r,k,()=>{
    shape('M-15 3 Q-15 -10 -1 -10 Q12 -10 15 1 Q17 10 2 10 Q-16 11 -15 3Z',grad(-8,11,cream,light),ink,3.2)
    if(pads){
      dot(0,3,6,4,'#fa9185');for(let i=-1;i<=1;i++)dot(i*7,i===0?-5:-3,2.45,2.35,'#ff9c91')
    }else{stroke('M-5 9 L-5 5 M3 9 L3 5',edge,2.1)}
  })
}
function tail(x,y,r,k=1){
  group(x,y,r,k,()=>{
    if(snow){
      shape('M13 4 C-1 24 -49 15 -50 -18 Q-52 -40 -31 -49 L-33 -54 Q-17 -55 -9 -47 C16 -39 14 -9 -6 -8 Q-24 -8 -20 -23 Q-21 -11 2 -14Z',grad(-50,12,light,fur,shade))
      stroke('M-26 -18 Q-30 -34 -16 -33 Q-7 -32 -8 -25',edge,3)
    }else{
      shape('M10 5 C-12 18 -53 -6 -53 -35 Q-53 -45 -46 -50 L-45 -44 Q-37 -52 -33 -41 Q-28 -13 -1 -16 L11 -15Z',grad(-46,8,light,fur,shade))
      fill('M-50 -31 Q-53 -40 -47 -45 L-46 -39 Q-38 -49 -35 -35 L-32 -27 L-39 -30 L-39 -24 L-44 -28 L-45 -22Z',cream)
      stroke('M-35 -13 Q-26 -3 -15 -3',edge,2.6)
    }
  })
}
function sit(mode='open',angle=0){
  group(169,snow?198:207,0,.97,()=>{g.scale(-1,1);tail(0,0,-.48,1)})
  dot(128,178,47,46,shade,ink)
  bothAt(128,0,()=>{
    dot(42,202,18,20,fur,ink);paw(43,215,.9)
  })
  shape('M90 140 Q85 153 90 164 L84 161 Q84 180 95 186 L95 216 L161 216 L161 188 Q174 182 172 162 L167 166 Q173 149 164 140Z',grad(146,220,shade,fur,light))
  fill('M97 153 Q93 170 105 183 L104 177 Q117 188 128 202 Q146 185 153 177 L152 184 Q165 173 159 153Z',cream)
  bothAt(128,0,()=>{
    stroke('M5 195 L5 213 M31 189 L31 212',ink,2.9);paw(18,214,1.05)
  })
  band(128,151,1.12); front(128,109,1.05,angle,mode)
}
function bothAt(x,y,fn){group(x,y,0,1,()=>both(fn))}
function held(){
  group(158,183,0,.7,()=>{g.scale(-1,1);tail(0,0,-.7)})
  shape('M92 102 C106 122 89 148 93 173 L88 168 Q84 192 98 201 L96 214 Q111 225 121 212 L127 198 Q129 194 133 201 L138 214 Q156 225 161 210 L157 197 Q172 181 167 166 L162 171 Q165 130 157 111Z',grad(125,225,shade,fur,light))
  dot(128,164,24,30,cream)
  bothAt(128,0,()=>{paw(21,214,.86,-.12,true);shape('M30 124 Q54 139 45 161 Q30 170 23 154 L19 137',fur,ink,3.1);paw(35,160,.88,-.15)})
  band(128,127,.95); front(128,90,.91,.065,'held')
}

// The distant legs lead by half a cycle. A planted paw moves back 32 units.
function leg(x,top,phase,back,far){
  let t=(phase+1)%1, swing=t>=.5, foot=swing? -16+32*(.5-.5*Math.cos(2*Math.PI*(t-.5))):16-64*t
  let lift=swing?Math.sin((t-.5)*2*Math.PI):0, y=224-top-14*lift-(far?3:0)
  group(x,top,0,1,()=>{
    let bend=back?-6:2
    shape(`M-15 0 Q-16 16 ${foot+bend-9} ${y-14} Q${foot-14} ${y} ${foot-2} ${y}
      L${foot+11} ${y} C${foot+22} ${y} ${foot+16} ${y-13} ${foot+10} ${y-14}
      Q16 14 14 0`,far?dark:grad(0,y,fur,fur,light))
    stroke(`M${foot+8} ${y-1} l0 -4`,edge,2)
  })
}
function profile(x,y,angle,bounce){
  group(x,y,angle,.96,()=>{
    if(snow){
      shape('M3 -31 Q12 -63 24 -60 Q32 -58 35 -23',light)
    }
    shape('M-42 -11 C-37 -48 14 -52 29 -33 Q41 -26 42 -7 L55 -3 Q64 1 58 13 Q54 31 31 34 Q6 43 -16 32 L-12 39 Q-40 34 -45 15 L-51 19 L-46 5 L-52 8Z',grad(-42,32,light,fur,fur,shade))
    if(snow){
      shape('M-32 -17 Q-41 -49 -32 -61 Q-27 -68 -3 -41 L1 -32',light)
      fill('M-28 -22 Q-34 -44 -29 -53 Q-20 -50 -10 -36Z','#ffafa6')
      stroke('M-31 2 L-25 -4 L-28 7',edge,2.3)
    } else group(-28,-21,bounce,.9,()=>{
      shape('M17 0 Q5 -17 -11 -4 C-29 10 -35 45 -14 50 Q4 55 12 34 L15 37 Q21 28 19 15',grad(-12,51,'#f9b356','#e5943b','#bf5c24'))
      fill('M-18 20 Q-16 -1 3 -3 Q-12 7 -11 18Z','#ffcd74')
      stroke('M-12 44 Q-1 46 4 35',edge,2.3)
    })
    fill('M16 18 Q23 2 42 -5 L54 -2 Q61 2 55 14 Q46 30 29 31 Q8 32 0 24Z',cream)
    eye(22,-3,'open',.84);dot(19,-18,6,2.7,light)
    dot(12,12,8,4,snow?'#ffb6b7':'#ffa97a')
    shape('M49 -5 Q56 -10 62 -4 Q64 1 58 5 Q50 5 49 -5Z','#382835',ink,2)
    dot(55,-3,2.8,1.5,'#ab9591')
    shape('M31 18 Q43 21 50 15 C54 34 41 35 38 26Z','#ff9397',ink,2.5)
    stroke('M26 13 Q37 26 55 12',ink,3)
  })
}
function walk(t){
  let s=Math.sin(t*2*Math.PI), bob=2*Math.cos(t*4*Math.PI)
  tail(83,155+bob,s*.24-.08,.98)
  leg(92,170+bob,t+.5,true,true);leg(156,168+bob,t+.1,false,true)
  shape(`M68 ${171+bob} C61 ${126+bob} 103 ${130+bob} 123 ${130+bob} Q143 ${128+bob} 146 ${105+bob} L188 ${127+bob} Q188 ${141+bob} 185 ${155+bob} L190 ${150+bob} Q191 ${170+bob} 179 ${175+bob} L186 ${175+bob} Q179 ${187+bob} 163 ${188+bob} Q127 ${198+bob} 86 ${185+bob} Q70 ${184+bob} 68 ${171+bob}Z`,grad(124,195,light,fur,shade))
  leg(84,166+bob,t,true,false);leg(164,170+bob,t+.6,false,false)
  group(0,bob,0,1,()=>{
    fill('M178 146 Q188 166 173 173 L180 174 Q179 182 170 186 L168 178 L164 181 Q150 162 153 142Z',cream)
    shape('M129 119 L181 131 L180 150 Q175 161 166 158 Q138 149 129 119Z',cloth,ink,3)
    dot(175,155,6.8,6.8,'#ffc956',ink,2.2)
    profile(168,108,.045*s,.22*s+.12)
  })
}
function lie(mode,stretch=false){
  tail(83,stretch?145:188,stretch?-.18:-.35,.96)
  if(stretch){
    leg(97,160,0,true,true)
    shape('M62 211 Q54 199 65 178 Q64 135 93 129 C122 122 127 159 166 165 Q191 177 199 208 L201 219 L144 219 Q97 168 85 196 L83 216Z',grad(130,224,light,fur,shade))
    paw(70,214,1)
  }else{
    shape('M55 194 Q55 151 116 154 Q166 146 181 204 Q179 221 139 221 L78 221 Q56 220 55 194Z',grad(152,224,light,fur,shade))
    stroke('M75 205 Q70 187 94 186',edge,2.3);paw(86,214,1)
  }
  band(152,201,1)
  front(155,mode==='sleep'?178:stretch?168:158,.91,stretch?.14:-.075,mode)
  paw(120,214,1.05);paw(187,214,1.05)
}
function cushion(){
  shape('M19 188 C24 160 64 156 128 156 C207 156 230 161 237 189 Q248 228 218 236 Q136 251 38 236 Q10 227 19 188Z',cloth,ink,4)
  dot(128,188,106,25,cloth2)
  stroke('M27 201 Q124 235 229 201',cream,3)
}
const names=['golden','samoyed']
function render(id,file,fn){
  c=createCanvas(1024,1024);g=c.getContext('2d');g.scale(4,4);g.lineJoin='round';g.lineCap='round'
  snow=id==='samoyed'
  ;[ink,light,fur,shade,dark,cream,cloth,cloth2,edge]=snow?
    ['#413444','#ffffff','#fffdf4','#d7dcf0','#b3b8d2','#ffffff','#ef5f58','#ffab8a','#938ba5']:
    ['#50291f','#ffe198','#ffc35e','#ed9843','#d77d36','#fff1c9','#168779','#66dcb6','#b45c26']
  if(!file.startsWith('app_icons/')) g.translate(0,27.5) // place paws just above the Dock
  fn()
  const f=path.join(out,id,file+'.png')
  fs.mkdirSync(path.dirname(f),{recursive:true});fs.writeFileSync(f,c.toBuffer('image/png'))
}
for(let id of names){
  const draw=(file,f)=>render(id,file,f)
  draw('poses/dialogue/hello',()=>sit('open',-.065))
  draw('poses/held/hug',held)
  draw('poses/resting/smile',()=>sit('happy',.13))
  draw('poses/resting/sleep',()=>lie('sleep'))
  draw('poses/resting/watch',()=>lie('quiet'))
  draw('poses/resting/tilt',()=>sit('open',.19))
  draw('poses/transition/stretch',()=>lie('happy',true))
  draw('poses/transition/yawn',()=>sit('yawn',-.11))
  draw('poses/transition/wink',()=>sit('wink',-.13))
  draw('app_icons/icon_empty',cushion)
  draw('app_icons/icon_sleep',()=>{cushion();group(1,-13,0,1,()=>lie('sleep'))})
  for(let i=0;i<12;i++)draw('animations/walk/walk_'+String(i+1).padStart(2,'0'),()=>walk(i/12))
  const manifest={id,name:id==='golden'?'麦芽 · 小金毛':'雪球 · 萨摩耶',author:'DockPups',
    canvas_width:1024,canvas_height:1024,default_anchor:{x:.5,y:.88},
    poses:{resting:'poses/resting',held:'poses/held',dialogue:'poses/dialogue',transition:'poses/transition'},
    animations:{walk:{fps:12,stride_length:256,frames:[]}},
    app_icons:{sleep:'app_icons/icon_sleep.png',empty:'app_icons/icon_empty.png'}}
  fs.writeFileSync(path.join(out,id,'manifest.json'),JSON.stringify(manifest,null,2)+'\n')
}



