from PIL import Image, ImageDraw
from pathlib import Path
import random, math, wave, struct
root=Path(__file__).parent
A=root/'assets'; A.mkdir(exist_ok=True)
rng=random.Random(741)

# Создает прозрачное RGBA-изображение заданного размера.
def canvas(w=32,h=32): return Image.new('RGBA',(w,h),(0,0,0,0))

# Преобразует шестнадцатеричную запись цвета в строку для Pillow.
def color(hex): return '#'+hex

# Сохраняет готовую текстуру в assets в формате PNG.
def save(im,n): im.save(A/(n+'.png'))

# Рисует заполненный прямоугольник.
def rect(d,xy,c): d.rectangle(xy,fill=c)

# Рисует многоугольник по вершинам.
def poly(d,pts,c): d.polygon(pts,fill=c)

# Генерирует тайл поверхности с выбранным узором и фиксированным seed.
def tile(base, flecks, style='grass', seed=1):
 r=random.Random(seed); im=Image.new('RGBA',(32,32),base); d=ImageDraw.Draw(im)
 if style=='stone':
  for y in range(0,32,8):
   for x in range(-8 if y%16 else 0,32,16):
    c=r.choice(flecks); rect(d,(x+1,y+1,x+14,y+6),c);d.line((x+1,y+1,x+14,y+1),fill='#ffffff20')
 elif style=='wood':
  for y in range(0,32,8):
   d.line((0,y,31,y),fill=flecks[0]);d.line((r.randrange(3,26),y+1,r.randrange(3,26),y+1),fill=flecks[1])
 else:
  for i in range(24):
   x=r.randrange(1,30);y=r.randrange(1,30);c=r.choice(flecks)
   d.line((x,y,min(31,x+r.randrange(1,4)),y),fill=c)
  if style=='grass':
   for i in range(7):
    x=r.randrange(2,30);y=r.randrange(3,30);d.line((x-1,y-2,x,y,x+1,y-2),fill=r.choice(flecks))
 return im
tiles=[
tile('#466d45',['#527f50','#3b633d','#5f8753'],seed=2),
tile('#4c7549',['#5d8652','#416940','#648c55'],seed=3),
tile('#9b805b',['#b79a71','#806849','#a78b63'],'dirt',4),
tile('#615b58',['#77716b','#827a71','#6a635c'],'stone',5),
tile('#625d59',['#8b8274','#6f6963','#7b736b'],'stone',6),
tile('#343d4d',['#434c5f','#4b5567','#3a4354'],'stone',7),
tile('#373e4c',['#4d5365','#414958','#454d5b'],'stone',8),
tile('#ad342a',['#f9812c','#f5b248','#e55726'],'dirt',9),
tile('#382d36',['#4d3940','#573c44','#68454a'],'dirt',10),
tile('#42313a',['#59404a','#64434a','#4c373f'],'dirt',11),
tile('#244b36',['#376747','#2d573b','#487854'],'grass',12),
tile('#683d36',['#955b44','#824a39','#b47453'],'stone',13),
tile('#222b3b',['#4b5364','#535b6b','#3e4759'],'stone',14),
tile('#2a212c',['#542b36','#63353b','#754140'],'stone',15),
tile('#2d5962',['#397786','#4a8891','#356773'],'dirt',16),
tile('#806044',['#513d30','#926f4d'],'wood',17),
tile('#715042',['#b48655','#634335','#926e4b'],'dirt',18),
tile('#4b7448',['#698e57','#355c3a'],'grass',19),
tile('#57404a',['#75505a','#49343c'],'dirt',20),
tile('#9b805b',['#d2b685','#6e5942'],'dirt',21),
tile('#433b40',['#64525a','#59464e'],'stone',22)]
# Distinct luminous lava flow lines, wall face edges, little flowers.
d=ImageDraw.Draw(tiles[7]);d.line([(0,8),(9,12),(21,7),(31,11)],fill='#ffb53b',width=2);d.line([(0,25),(11,19),(23,24),(31,20)],fill='#ef6b2b',width=2)
for i in [11,12,13]:
 d=ImageDraw.Draw(tiles[i]);rect(d,(0,0,31,3),'#9d7965' if i==11 else '#6b6b7c' if i==12 else '#75444c');rect(d,(0,28,31,31),'#221f2a')
d=ImageDraw.Draw(tiles[17])
for x,y,c in [(4,9,'#e7d98b'),(19,24,'#df9f9e'),(27,8,'#e7d98b')]:rect(d,(x,y,x+2,y+2),c);rect(d,(x+1,y+1,x+1,y+1),'#fff3cf')
atlas=Image.new('RGBA',(32*len(tiles),32))
for i,t in enumerate(tiles):atlas.paste(t,(i*32,0))
save(atlas,'terrain')
# Characters: 4 directions x 4 frames, same 32-pixel grid. Silhouettes, eyes, gear.

# Генерирует спрайтшит персонажа: четыре направления и четыре кадра.
def person(name,coat,light,skin='#ddaa82',hair='#49313d',kind='human'):
 sheet=canvas(128,128)
 for row in range(4):
  for f in range(4):
   im=canvas();d=ImageDraw.Draw(im);bob=[0,-1,0,1][f]
   d.ellipse((6,25,26,30),fill='#211d2b77')
   if kind=='slime':
    d.ellipse((4,12+bob,27,28),fill='#253c35');d.ellipse((6,10+bob,25,25),fill=coat);d.ellipse((9,12+bob,14,15+bob),fill=light)
    rect(d,(11,19+bob,12,21+bob),'#1d3031');rect(d,(20,19+bob,21,21+bob),'#1d3031')
   elif kind=='dragon':
    poly(d,[(15,13),(2,5),(3,21),(11,26),(16,19),(22,26),(30,21),(30,5),(18,13)],'#402638')
    poly(d,[(15,13),(3,6+f%2*2),(5,19),(12,23),(17,17),(25,23),(28,19),(29,6+f%2*2),(19,13)],coat)
    poly(d,[(16,12),(9,19),(11,28),(22,28),(24,17)],'#6e3135')
    rect(d,(11,6+bob,21,18+bob),'#352332');rect(d,(12,7+bob,20,17+bob),coat);rect(d,(13,10+bob,19,12+bob),light)
    poly(d,[(11,8+bob),(10,2+bob),(15,7+bob)],'#f5cd91');poly(d,[(20,7+bob),(23,2+bob),(22,10+bob)],'#f5cd91')
    rect(d,(13,13+bob,14,14+bob),'#ffdf67');rect(d,(18,13+bob,19,14+bob),'#ffdf67')
    poly(d,[(19,24),(30,28),(22,30)],coat)
   else:
    # Feet and dark outline
    leg=[0,1,0,-1][f]
    rect(d,(9,23+bob,14,28+leg),'#292534');rect(d,(17,23+bob,22,28-leg),'#292534')
    rect(d,(10,23+bob,13,26+leg),'#715649');rect(d,(18,23+bob,21,26-leg),'#715649')
    rect(d,(7,13+bob,24,24+bob),'#272535');rect(d,(9,14+bob,22,23+bob),coat)
    rect(d,(10,14+bob,14,19+bob),light);rect(d,(9,21+bob,22,22+bob),'#322e38');rect(d,(15,21+bob,17,22+bob),'#dda65c')
    rect(d,(10,4+bob,21,14+bob),'#292533');rect(d,(11,5+bob,20,13+bob),skin)
    rect(d,(10,4+bob,21,7+bob),hair);rect(d,(10,7+bob,11,10+bob),hair)
    if row==1: rect(d,(11,7+bob,20,13+bob),hair)
    else:
     ex=13 if row!=3 else 15;rect(d,(ex,9+bob,ex+1,10+bob),'#252633');rect(d,(18,9+bob,19,10+bob),'#252633')
    if kind=='knight':
     rect(d,(10,4+bob,21,8+bob),'#718e9a');rect(d,(11,4+bob,20,5+bob),'#b2ccd0');rect(d,(10,8+bob,21,9+bob),'#4a6678')
     rect(d,(5,14+bob,8,22+bob),'#354756');rect(d,(6,15+bob,7,20+bob),'#b6ad78')
    if kind=='skeleton':
     rect(d,(11,5+bob,20,13+bob),'#d0cabb');rect(d,(12,9+bob,14,11+bob),'#353343');rect(d,(17,9+bob,19,11+bob),'#353343');rect(d,(15,12+bob,16,13+bob),'#514653')
    if kind=='demon':
     poly(d,[(10,7+bob),(8,1+bob),(14,5+bob)],'#f9ba6d');poly(d,[(20,5+bob),(24,1+bob),(22,7+bob)],'#f9ba6d');rect(d,(12,9+bob,14,10+bob),'#ffe16e');rect(d,(18,9+bob,20,10+bob),'#ffe16e')
    if kind=='knight' or kind=='skeleton' or kind=='demon':
     d.line((24,23+bob,29,10+bob),fill='#28313d',width=3);d.line((24,22+bob,29,10+bob),fill='#dbe4c6',width=1);rect(d,(22,20+bob,26,21+bob),'#d39b55')
   sheet.paste(im,(f*32,row*32))
 save(sheet,name)
person('hero','#397b9a','#65b2b5',kind='knight')
person('slime','#5e9c60','#a4d17e',kind='slime')
person('bandit','#9c6647','#d4a36a',skin='#c69c7b',kind='human')
person('villager','#9477a1','#bfa1c3')
person('merchant','#b78a54','#d4ba74')
person('skeleton','#5b627c','#939ba6',skin='#d7d1b9',kind='skeleton')
person('guard','#66697e','#a6a6b0',skin='#9b887b',kind='knight')
person('demon','#bd4e41','#f18156',skin='#c95c46',kind='demon')
person('dragon','#d24c39','#f28b46',kind='dragon')
# Props rendered as textured world objects.
im=canvas(48,64);d=ImageDraw.Draw(im);d.ellipse((6,53,43,62),fill='#27372c80');rect(d,(20,29,28,58),'#4d392f');rect(d,(22,33,25,57),'#9c7650')
for box,col in [((3,23,44,52),'#294a36'),((0,13,42,45),'#365e3e'),((5,2,43,37),'#3a6b43'),((10,5,34,27),'#54854c'),((7,19,30,39),'#4b7946')]:d.ellipse(box,fill=col)
for x,y in [(10,12),(19,8),(29,17),(8,28),(33,29)]:rect(d,(x,y,x+4,y+2),'#709353')
save(im,'tree')
im=canvas(96,80);d=ImageDraw.Draw(im);rect(d,(6,28,89,75),'#453137');rect(d,(9,31,86,72),'#b8956a')
for x in [15,61]:rect(d,(x,43,x+18,59),'#443a3c');rect(d,(x+2,45,x+16,57),'#9ac2ba');d.line((x+9,45,x+9,57),fill='#6b756d',width=2)
rect(d,(38,49,56,74),'#513b37');rect(d,(41,51,53,72),'#795640');rect(d,(50,62,51,63),'#e2af6a')
poly(d,[(0,31),(47,1),(95,31),(90,38),(5,38)],'#453039');poly(d,[(4,30),(47,5),(91,30),(85,33),(10,33)],'#a45045')
for y in range(15,35,5):d.line((max(5,47-(y-2)*2),y,min(90,47+(y-2)*2),y),fill='#c16b51',width=2)
rect(d,(67,10,75,25),'#664d46');rect(d,(65,9,77,11),'#9c7760')
save(im,'house')
im=canvas(40,40);d=ImageDraw.Draw(im);d.ellipse((1,27,38,38),fill='#1d253080');poly(d,[(1,29),(6,14),(18,5),(33,9),(39,28),(30,35),(9,35)],'#373943');poly(d,[(6,14),(18,6),(32,10),(24,23),(6,25)],'#72727a');poly(d,[(24,23),(32,10),(37,29),(27,33)],'#4c4e59');save(im,'rock')
im=canvas(32,48);d=ImageDraw.Draw(im);rect(d,(11,13,20,46),'#3d3947');rect(d,(13,15,18,44),'#776b65');rect(d,(7,11,24,17),'#4e494f');rect(d,(7,42,24,47),'#4e494f');d.ellipse((6,1,25,15),fill='#ef7d37');d.ellipse((10,3,21,13),fill='#ffe09a');save(im,'torch')
im=canvas(48,48);d=ImageDraw.Draw(im);rect(d,(1,0,46,47),'#382b35');rect(d,(4,2,43,47),'#ae8250');rect(d,(8,6,39,47),'#624538')
for x in range(10,40,7):rect(d,(x,7,x+3,46),'#96673f')
for y in [12,35]:rect(d,(8,y,39,y+4),'#45404a');rect(d,(11,y+1,12,y+2),'#ddbb79');rect(d,(35,y+1,36,y+2),'#ddbb79')
rect(d,(31,23,35,28),'#e5bf74');save(im,'door')
im=canvas(48,48);d=ImageDraw.Draw(im);rect(d,(0,0,7,47),'#594555');rect(d,(40,0,47,47),'#594555');rect(d,(0,0,47,6),'#946e64');rect(d,(1,1,46,2),'#c3a18a');save(im,'door_open')
im=canvas(48,48);d=ImageDraw.Draw(im);d.ellipse((2,6,45,46),fill='#2f2c3b');d.ellipse((6,9,41,43),fill='#b88d55');d.ellipse((10,13,37,39),fill='#394f5b');d.ellipse((14,17,33,35),fill='#8dd4cd');d.ellipse((18,20,29,31),fill='#defff1');save(im,'portal')
im=canvas(32,32);d=ImageDraw.Draw(im);rect(d,(1,1,30,30),'#5a4a4b');rect(d,(3,3,28,28),'#8b7569')
for y in [8,19]:
 for x in [7,15,23]:rect(d,(x-2,y-2,x+2,y+2),'#3b333d')
save(im,'trap')
im2=im.copy();d=ImageDraw.Draw(im2)
for y in [8,19]:
 for x in [7,15,23]:poly(d,[(x-3,y+3),(x,y-6),(x+3,y+3)],'#d9d3bb');d.line((x,y-5,x,y+2),fill='#f8ebd3')
save(im2,'trap_on')
# Icons with highlighted pixel outlines.
for name in ['coin','key','potion','seal','sword1','sword2','sword3','sword4','armor1','armor2','armor3','armor4']:
 im=canvas(32,32);d=ImageDraw.Draw(im);d.ellipse((5,25,27,30),fill='#221e2c70')
 if name=='coin':
  d.ellipse((6,5,26,26),fill='#5b4235');d.ellipse((8,6,24,24),fill='#ca913b');d.ellipse((11,8,21,22),fill='#f2cd72');rect(d,(15,10,17,20),'#ad7438')
 elif name=='key':
  d.ellipse((4,5,16,17),fill='#584435');d.ellipse((6,7,14,15),outline='#f4cf73',width=3);d.line((13,14,26,25),fill='#5b4235',width=5);d.line((13,14,26,25),fill='#e8bd60',width=3);d.line((22,20,26,17),fill='#e8bd60',width=3)
 elif name=='potion':
  rect(d,(12,4,19,10),'#c8a874');poly(d,[(11,10),(20,10),(25,20),(22,28),(9,28),(6,20)],'#4b3546');poly(d,[(12,12),(19,12),(22,20),(20,25),(11,25),(9,20)],'#d85e69');rect(d,(11,16,13,21),'#f4afad')
 elif name=='seal':
  poly(d,[(16,2),(27,11),(24,24),(16,29),(8,24),(5,11)],'#493d4f');poly(d,[(16,5),(24,12),(21,22),(16,26),(11,22),(8,12)],'#6dc9c2');poly(d,[(16,6),(20,14),(16,22),(12,14)],'#d9fff0')
 elif name.startswith('sword'):
  tier=int(name[-1]);c=['#b5b4aa','#d9e3ca','#a7d8f6','#ff9970'][tier-1]
  poly(d,[(8,20),(23,5),(29,3),(27,10),(13,25)],'#34303c');poly(d,[(10,20),(24,6),(27,5),(25,10),(13,23)],c);d.line((11,21,26,6),fill='#f9ead4',width=1);d.line((6,17,16,27),fill='#a87d4d',width=3);d.line((10,23,5,29),fill='#593b37',width=4)
 else:
  tier=int(name[-1]);c=['#9c866d','#b0bfc6','#8cadd0','#d36350'][tier-1]
  poly(d,[(11,5),(21,5),(29,12),(25,19),(23,29),(9,29),(7,19),(3,12)],'#393342');poly(d,[(12,7),(20,7),(26,13),(22,19),(21,26),(11,26),(10,19),(6,13)],c);rect(d,(13,9,18,13),'#4c4651');d.line((10,20,22,20),fill='#e1bb79',width=2)
 save(im,name)
# Original synthesized sound effects, short and subtle.

# Синтезирует звуковой эффект и сохраняет его как WAV.
def tone(n, notes, duration=.17, amp=.22):
 rate=22050; frames=[]
 for i in range(int(rate*duration)):
  t=i/rate; f=notes[min(len(notes)-1,int(t/duration*len(notes)))]; env=max(0,1-t/duration)**1.5*min(1,t/.008)
  v=int(32767*amp*env*(math.sin(2*math.pi*f*t)+.18*math.sin(4*math.pi*f*t))/1.18);frames.append(struct.pack('<h',v))
 with wave.open(str(A/(n+'.wav')),'wb') as w:w.setparams((1,2,rate,0,'NONE','not compressed'));w.writeframes(b''.join(frames))
tone('pickup_sound',[660,880,1100],.22);tone('attack_sound',[220,150,90],.13);tone('hurt_sound',[140,110],.18);tone('door_sound',[165,220,330],.25);tone('victory_sound',[440,550,660,880],.7)
# Layout CSV. Per map 50x34 cells, each 48x48 world pixels.
W,H=50,34

# Генерирует карту одной главы: стены, комнаты, дороги и выход.
def level(n):
 r=random.Random(600+n); base=[0,3,5,8][n]; alt=base+1; wall=10+n
 g=[[wall if x==0 or y==0 or x==W-1 or y==H-1 else ((17 if n==0 and r.random()<.065 else (alt if r.random()<.30 else base))) for x in range(W)] for y in range(H)]

 # Заполняет прямоугольную область карты заданным ID тайла.
 def fill(x,y,w,h,t):
  for a in range(y,y+h):
   for b in range(x,x+w):g[a][b]=t

 # Создает комнату со стенами, полом и проходом для двери.
 def room(x,y,w,h,doorx,doory,floor):
  fill(x,y,w,h,wall);fill(x+1,y+1,w-2,h-2,floor);g[doory][doorx]=floor
 # Each map has reachable main road and two walled treasure rooms with 1-tile doors.
 if n==0:
  fill(2,15,46,3,2);fill(6,7,3,9,2);fill(25,17,3,10,2);fill(39,7,3,9,2)
  fill(15,4,6,5,14);fill(17,5,3,3,14)
  room(31,20,13,10,36,20,15);room(11,21,10,9,15,21,2)
 elif n==1:
  fill(2,15,46,3,2);fill(23,2,4,30,2);fill(7,6,12,2,2);fill(30,8,14,2,2)
  room(32,20,12,10,37,20,15);room(7,21,12,9,12,21,15)
 elif n==2:
  fill(2,15,46,3,6);fill(2,8,2,21,6)
  # Long castle galleries with wide openings and pillars, not a maze dead end.
  for x,y,w,h in [(10,2,1,10),(10,13,1,2),(20,2,1,7),(20,11,1,4),(30,2,1,7),(30,11,1,4),(40,2,1,10),(40,13,1,2),(6,19,3,1),(22,19,6,1)]:
   fill(x,y,w,h,wall)
  room(32,20,13,11,38,20,6);room(10,22,11,9,15,22,6)
 elif n==3:
  fill(2,15,46,3,18);fill(20,4,3,11,18);fill(25,18,3,13,18)
  for x,y,w,h in [(6,4,9,7),(30,3,9,8),(4,22,5,7),(22,22,3,8)]:fill(x,y,w,h,7)
  room(32,20,15,12,39,20,9);room(11,22,10,9,15,22,9)
 # Exit and start pads remain passable.
 fill(2,15,3,3,19);fill(46,15,3,3,19)
 (A/('level'+str(n+1)+'.csv')).write_text('\n'.join(','.join(map(str,row)) for row in g)+'\n')
for n in range(4):level(n)

# Дополнительные детали окружения для расширенных локаций.
# Домик с зелёной крышей отличается от городского дома.
im=Image.open(A/'house.png').convert('RGBA')
for y in range(im.height):
    for x in range(im.width):
        r,g,b,a=im.getpixel((x,y))
        if a and r>g*1.35 and y<38:
            im.putpixel((x,y),(int(r*.65),min(255,int(g*1.45)),int(b*.93),a))
save(im,'cottage')

im=canvas(32,28)
d=ImageDraw.Draw(im)
d.ellipse((2,18,30,26),fill='#27372c80')
for box,col in [((2,7,17,23),'#315a3b'),((12,4,30,23),'#3e7345'),((6,2,23,18),'#5f9050')]:
    d.ellipse(box,fill=col)
for x,y in [(8,12),(21,16),(15,6)]:
    rect(d,(x,y,x+2,y+2),'#b2ad61')
save(im,'shrub')

im=canvas(28,32)
d=ImageDraw.Draw(im)
d.ellipse((2,2,25,11),fill='#342a2b')
rect(d,(3,6,24,28),'#674631')
rect(d,(6,7,21,27),'#a37748')
for x in [9,15,20]:
    d.line((x,8,x,26),fill='#785039')
for y in [10,23]:
    rect(d,(3,y,24,y+3),'#45404a')
d.ellipse((4,2,23,9),fill='#b9925a')
save(im,'barrel')

im=canvas(32,36)
d=ImageDraw.Draw(im)
d.ellipse((2,26,30,34),fill='#272030')
for pts,col in [
    ([(3,28),(3,16),(9,9),(14,24),(11,32)],'#8d333c'),
    ([(10,30),(10,10),(18,1),(24,10),(25,28),(18,34)],'#cc4c43'),
    ([(18,1),(18,22),(10,10)],'#ff9f64'),
    ([(18,22),(24,10),(25,28),(18,34)],'#9b3d41'),
    ([(22,30),(25,14),(30,12),(31,25),(27,32)],'#e67442')]:
    poly(d,pts,col)
save(im,'crystal')

im=canvas(40,28)
d=ImageDraw.Draw(im)
d.ellipse((3,19,37,26),fill='#261f2b80')
d.line((7,21,28,8),fill='#77635e',width=5)
d.line((7,20,28,7),fill='#c0ae97',width=3)
for x,y in [(7,20),(28,7),(30,9)]:
    d.ellipse((x-2,y-2,x+2,y+2),fill='#d1bda1')
d.ellipse((19,10,35,24),fill='#7c6b65')
d.ellipse((20,10,34,21),fill='#c2b19b')
rect(d,(24,16,26,18),'#403540')
rect(d,(29,16,31,18),'#403540')
rect(d,(26,21,30,24),'#baa58e')
save(im,'bones')

# Мирные животные: те же 4 направления x 4 кадра, что и у персонажей.

# Генерирует четыре направления и четыре кадра анимации животного.
def animal_sheet(name):
    sheet=canvas(128,128)
    for row in range(4):
        for frame in range(4):
            im=canvas()
            d=ImageDraw.Draw(im)
            shift=[0,1,0,-1][frame]
            d.ellipse((5,25,27,30),fill='#211d2b66')
            if name=='deer':
                d.ellipse((6,14,25,24),fill='#583b31')
                d.ellipse((7,14,24,22),fill='#aa7750')
                for x in [9,20]:
                    rect(d,(x,22,x+2,27+shift),'#674635')
                rect(d,(8,16,11,17),'#e2b786')
                rect(d,(15,15,18,16),'#e2b786')
                hx=8 if row==2 else 23 if row==3 else 16
                d.ellipse((hx-5,6,hx+5,18),fill='#ad8058')
                for dx in [-4,4]:
                    d.line((hx+dx,8,hx+dx,2),fill='#e2bc82',width=2)
                    d.line((hx+dx,4,hx+dx+(-2 if dx<0 else 2),2),fill='#e2bc82')
                d.point((hx+2,11),fill='#201d26')
                rect(d,(hx-2,15,hx+2,16),'#553c36')
            else:
                d.ellipse((6,12,24,25),fill='#bda88a')
                d.ellipse((7,12,23,23),fill='#f0dfc0')
                d.ellipse((9,16,19,23),fill='#d2bfa0')
                hx=9 if row==2 else 24 if row==3 else 16
                d.ellipse((hx-5,7,hx+5,17),fill='#f6e8d2')
                rect(d,(hx-2,4,hx+2,8),'#c55d49')
                d.point((hx+2,11),fill='#332d34')
                poly(d,[(hx+3,12),(hx+7,14),(hx+3,15)],'#e4ae52')
                for x in [12,19]:
                    rect(d,(x,24,x+1,27+shift),'#bb8847')
            sheet.paste(im,(frame*32,row*32))
    save(sheet,name)
animal_sheet('deer')
animal_sheet('chicken')

print('Generated',len(list(A.glob('*'))),'assets')

