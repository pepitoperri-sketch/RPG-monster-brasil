/* Lendas do Brasil - demo 0.1 (GBA, sem bibliotecas) */
typedef unsigned short u16; typedef unsigned char u8; typedef unsigned int u32;
#define REG(a) (*(volatile u16*)(a))
#define VRAM ((volatile u16*)0x06000000)
#define SRAM ((volatile u8*)0x0E000000)
#define RGB(r,g,b) ((r)|((g)<<5)|((b)<<10))
enum {KA=1,KB=2,SEL=4,START=8,RIGHT=16,LEFT=32,UP=64,DOWN=128,KR=256,KL=512};
__attribute__((used)) const char savetype[]="SRAM_V113";

static void vsync(void){while(REG(0x04000006)>=160);while(REG(0x04000006)<160);}
static u32 frames,seed=12345;
static int key(void){static u16 old; u16 now,hit;
  do{vsync();frames++;now=~REG(0x04000130)&0x3FF;hit=now&~old;old=now;}while(!hit);
  seed^=frames*2654435761u; return hit;}
static int rnd(int n){seed=seed*1103515245u+12345;return (seed>>16)%n;}
static void box(int x,int y,int w,int h,u16 c){for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)VRAM[j*240+i]=c;}

/* fonte 3x5 */
static const u16 font[36]={ /* A-Z, 0-9 */
0x2BED,0x6BAE,0x3923,0x6B6E,0x79A7,0x79A4,0x396B,0x5BED,0x7497,0x126A,0x5BAD,0x4927,0x5FED,
0x6B6D,0x2B6A,0x6BA4,0x2B73,0x6BAD,0x388E,0x7492,0x5B6F,0x5B6A,0x5BFD,0x5AAD,0x5A92,0x72A7,
0x7B6F,0x2C97,0x62A7,0x628E,0x5BC9,0x798E,0x39EF,0x72A4,0x7BEF,0x7BCE};
static void text(int x,int y,const char*s,u16 c){
  for(;*s;s++,x+=8){int g=-1;
    if(*s>='A'&&*s<='Z')g=*s-'A'; else if(*s>='0'&&*s<='9')g=26+*s-'0';
    if(g>=0){for(int i=0;i<15;i++)if(font[g]>>(14-i)&1)box(x+(i%3)*2,y+(i/3)*2,2,2,c);}
    else if(*s=='.')box(x+2,y+8,2,2,c); else if(*s=='!'){box(x+2,y,2,6,c);box(x+2,y+8,2,2,c);}
  }}
static void num(int x,int y,int v,u16 c){char b[8];int i=7;b[7]=0;do{b[--i]='0'+v%10;v/=10;}while(v&&i);text(x,y,b+i,c);}
static void say(const char*a,const char*b){
  box(0,120,240,40,RGB(31,31,31));text(6,126,a,0);text(6,142,b,0);while(!(key()&KA));}

/* criaturas */
enum{NORMAL,FOGO,AGUA,PLANTA};
typedef struct{const char*name;u8 type,hp,atk;u16 color;const char*art[8];}Sp;
static const Sp sp[9]={
{"BRASONCA",FOGO,22,7,RGB(31,18,2),{"X......X","XXXXXXXX","X.XXXX.X","XXXXXXXX",".XX..XX.","..XXXX..",".X.XX.X.",".XX..XX."}},
{"BOTURI",AGUA,24,6,RGB(31,14,22),{"....XX..","...XXXX.","..XX.XXX","XXXXXXXX",".XXXXX..","..XXX...",".XX.....","XX.XX..."}},
{"MIQUIM",PLANTA,23,6,RGB(8,24,6),{"..XXXX..",".XXXXXX.","XX.XX.XX","XXXXXXXX",".X....X.","..XXXX.X","..X..X.X",".XX..XXX"}},
{"CAPIVO",NORMAL,20,5,RGB(20,12,5),{"........",".X...X..",".XXXXX..","XX.XXXX.","XXXXXXXX","XXXXXXXX",".X.XX.X.",".X.XX.X."}},
{"ARARAI",NORMAL,17,6,RGB(3,12,31),{"...XXX..","..XX.XXX","..XXXXX.","X.XXXX..","XXXXXXX.",".XXXXX..","...XX...","..XXXX.."}},
{"TATUZITO",PLANTA,21,5,RGB(18,18,14),{"........","..XXXX..",".X.XX.X.","X.XX.XXX","XXXXXX.X","XXXXXXXX",".X....X.","........"}},
{"SACIRI",FOGO,18,6,RGB(28,3,3),{"...XX...","..XXXX..",".XXXXXX.","..X..X..","..XXXX..","...XX...","...XX...","..XXX..."}},
{"ONCARAO",FOGO,34,11,RGB(31,13,0),{"XX....XX","XXXXXXXX","X..XX..X","XXXXXXXX","XX....XX","XXXXXXXX","XXXXXXXX","XX.XX.XX"}},
{"BOTOMAR",AGUA,37,10,RGB(27,8,22),{"...XXXX.","..XXXXXX",".XXX.XXX","XXXXXXXX","XXXXXXX.",".XXXXX..","XXXXX...","XX.XXX.."}},
};
typedef struct{u8 id,lv,hp,xp;}Mon;
static struct{u32 magic;u8 map,x,y,n,redes,acaraje,flags;u16 money;Mon t[6];}g;
static int maxhp(Mon*m){return sp[m->id].hp+m->lv*2;}
static Mon make(int id,int lv){Mon m={id,lv,0,0};m.hp=maxhp(&m);return m;}
static void art(int id,int x,int y,int s){for(int j=0;j<8;j++)for(int i=0;i<8;i++)
  if(sp[id].art[j][i]=='X')box(x+i*s,y+j*s,s,s,sp[id].color);}
static void heal(void){for(int i=0;i<g.n;i++)g.t[i].hp=maxhp(&g.t[i]);}
static int alive(void){for(int i=0;i<g.n;i++)if(g.t[i].hp)return i;return -1;}

static void save(void){g.magic=0x42524131;u8*p=(u8*)&g,sum=0;
  for(u32 i=0;i<sizeof g;i++){SRAM[i]=p[i];sum+=p[i];}SRAM[sizeof g]=sum;}
static int load(void){u8*p=(u8*)&g,sum=0;for(u32 i=0;i<sizeof g;i++){p[i]=SRAM[i];sum+=p[i];}
  return g.magic==0x42524131&&sum==SRAM[sizeof g];}

/* batalha: 1 venceu ou capturou, 0 perdeu ou fugiu */
static int hit(Mon*a,Mon*d){
  int dmg=sp[a->id].atk+a->lv/2+rnd(4);u8 x=sp[a->id].type,y=sp[d->id].type;
  if((x==FOGO&&y==PLANTA)||(x==PLANTA&&y==AGUA)||(x==AGUA&&y==FOGO))dmg=dmg*3/2;
  d->hp=dmg>=d->hp?0:d->hp-dmg;return dmg;}
static void bar(int x,int y,Mon*m){text(x,y,sp[m->id].name,0);text(x,y+14,"NV",0);num(x+24,y+14,m->lv,0);
  text(x+56,y+14,"HP",0);num(x+80,y+14,m->hp,0);}
static int battle(Mon foe,int trainer){
  int cur=alive();if(cur<0)return 0;
  for(;;){Mon*me=&g.t[cur];
    box(0,0,240,160,RGB(24,29,31));bar(8,8,&foe);art(foe.id,168,8,7);bar(128,86,me);art(me->id,16,56,7);
    box(0,120,240,40,RGB(31,31,31));text(6,124,"A ATACAR   B FUGIR",0);
    text(6,136,"R REDE",0);num(70,136,g.redes,0);text(110,136,"L ACARAJE",0);num(198,136,g.acaraje,0);
    text(6,148,"SELECT TROCAR",0);
    int k=key();
    if(k&KA){hit(me,&foe);}
    else if(k&KB){if(!trainer){say("VOCE FUGIU.","");return 0;}say("NAO DA PARA FUGIR!","");continue;}
    else if(k&KR){if(trainer||!g.redes||g.n>=6){say("NAO PODE USAR REDE.","");continue;}
      g.redes--;if(rnd(maxhp(&foe))>=foe.hp*3/4){g.t[g.n++]=foe;say("CAPTURADO!",sp[foe.id].name);return 1;}
      say("ESCAPOU DA REDE!","");}
    else if(k&KL){if(!g.acaraje){say("SEM ACARAJE.","");continue;}
      g.acaraje--;int h=me->hp+20;me->hp=h>maxhp(me)?maxhp(me):h;}
    else if(k&SEL){int i=cur;do i=(i+1)%g.n;while(!g.t[i].hp);if(i==cur)continue;cur=i;me=&g.t[cur];}
    else continue;
    if(!foe.hp){me->xp+=foe.lv*5;say("VITORIA!","GANHOU EXPERIENCIA.");g.money+=foe.lv*10;
      while(me->xp>=me->lv*4){me->xp-=me->lv*4;me->lv++;me->hp+=2;say(sp[me->id].name,"SUBIU DE NIVEL!");
        if(me->lv>=9&&me->id<2){me->id+=7;say("EVOLUIU PARA",sp[me->id].name);}}
      return 1;}
    hit(&foe,me);
    if(!me->hp){say(sp[me->id].name,"DESMAIOU!");cur=alive();if(cur<0){heal();g.map=0;g.x=7;g.y=8;
      say("SUA EQUIPE CAIU.","VOLTANDO PARA SALVADOR.");return 0;}}
  }}

/* mapas 15x10: # predio, ~ mar, T arvore, g mato, C cura, L loja, M casa, P ginasio, E saida, N pessoa, R rival */
static const char*maps[6][10]={
{"TTTTTTTTTTTTTTT","T###..###..###T","T#C#..#L#..#M#T","T.............T","T.....N........",
 "T.............T","T..###........T","T..#P#........T","T.............T","~~~~~~~~~~~~~~~"},
{"TTTTTTTTTTTTTTT","Tgggg..gggggTTT","Tgggg..gggggggT","TTT.......ggggT","....ggg........",
 "TggggggTT..R..T","TggggggTT.....T","Tgg....gggggggT","Tgg....gggggggT","TTTTTTTTTTTTTTT"},
#define SALA {"###############","#.............#","#......N......#","#.............#","#.............#",\
 "#.............#","#.............#","#.............#","#.............#","#######E#######"}
SALA,SALA,SALA,SALA};
static const int doorx[4]={2,8,12,4},doory[4]={2,2,2,7};

static void tile(int x,int y,char c){
  u16 col=c=='#'?RGB(27,13,8):c=='~'?RGB(3,14,27):c=='T'?RGB(2,13,4):c=='g'?RGB(10,22,4):
    (c=='C'||c=='L'||c=='M'||c=='P'||c=='E')?RGB(10,5,2):g.map>1?RGB(29,26,19):RGB(25,24,18);
  box(x*16,y*16,16,16,col);
  if(c=='g')for(int i=2;i<14;i+=4)box(x*16+i,y*16+6,2,8,RGB(2,15,2));
  if(c=='#')box(x*16+5,y*16+4,6,6,RGB(31,30,12));
  if(c=='C'||c=='L'||c=='P'){char s[2]={c,0};text(x*16+5,y*16+3,s,RGB(31,31,31));}
  if(c=='N'||c=='R'){box(x*16+4,y*16+1,8,6,RGB(21,13,8));box(x*16+3,y*16+7,10,8,c=='R'?RGB(20,2,24):RGB(31,31,31));}}
static void draw(void){for(int y=0;y<10;y++)for(int x=0;x<15;x++){char c=maps[g.map][y][x];
    if(c=='R'&&(g.flags&1))c='.';tile(x,y,c);}
  box(g.x*16+4,g.y*16+1,8,6,RGB(18,10,6));box(g.x*16+3,g.y*16+7,10,8,RGB(31,27,0));}

static void talk(void){
  if(g.map==0){say("BEM VINDO A SALVADOR!","PREDIOS C L M P ABREM.");say("A ROTA DO DENDE FICA","A LESTE DA CIDADE.");}
  else if(g.map==2){heal();say("CENTRO DE CURA.","SUA EQUIPE DESCANSOU!");}
  else if(g.map==3){if(g.money>=100){g.money-=100;g.redes+=3;g.acaraje+=1;say("COMPRA FEITA POR 100.","3 REDES E 1 ACARAJE.");}
    else say("VOLTE COM 100 REAIS.","");}
  else if(g.map==4){say("VO ZEFA. O CONSORCIO","CINZA SECOU O MANGUE.");say("OS ENCANTADOS SUMIRAM.","DESCUBRA O MOTIVO!");}
  else if(g.map==5){if(g.flags&1)say("MESTRE CAETE. O GINASIO","ABRE NA PROXIMA VERSAO.");
    else say("MESTRE CAETE. VENCA A","BIA NA ROTA PRIMEIRO.");}}

static void intro(void){
  int s=0;for(;;){box(0,0,240,160,RGB(3,8,14));text(52,12,"LENDAS DO BRASIL",RGB(31,28,4));
    text(24,36,"ESCOLHA SEU PARCEIRO",RGB(31,31,31));
    for(int i=0;i<3;i++){art(i,24+i*76,62,6);if(i==s)box(24+i*76,114,48,4,RGB(31,28,4));}
    text(88,136,sp[s].name,RGB(31,31,31));int k=key();
    if(k&LEFT)s=(s+2)%3;if(k&RIGHT)s=(s+1)%3;if(k&KA)break;}
  g.map=0;g.x=7;g.y=5;g.n=1;g.redes=5;g.acaraje=2;g.flags=0;g.money=200;g.t[0]=make(s,5);
  say("O MANGUE ESTA SECANDO.","SUA JORNADA COMECA!");say("SETAS ANDAM. A FALA.","START SALVA.");}

int main(void){
  REG(0x04000000)=0x0403; /* modo 3 */
  box(0,0,240,160,0);text(52,60,"LENDAS DO BRASIL",RGB(31,28,4));text(72,90,"APERTE A",RGB(31,31,31));
  while(!(key()&KA));
  if(!load())intro();
  for(;;){draw();int k=key();
    if(k&START){save();say("JOGO SALVO!","");continue;}
    int dx=(k&RIGHT)?1:(k&LEFT)?-1:0,dy=dx?0:(k&DOWN)?1:(k&UP)?-1:0;
    if(k&KA){static const int d[4][2]={{1,0},{-1,0},{0,1},{0,-1}};
      for(int i=0;i<4;i++){int x=g.x+d[i][0],y=g.y+d[i][1];if(x<0||x>14||y<0||y>9)continue;
        char c=maps[g.map][y][x];if(c=='N'){talk();break;}}continue;}
    if(!dx&&!dy)continue;
    int x=g.x+dx,y=g.y+dy;
    if(x>14){if(g.map==0){g.map=1;g.x=0;}continue;}
    if(x<0){if(g.map==1){g.map=0;g.x=14;}continue;}
    if(y<0||y>9)continue;
    char c=maps[g.map][y][x];
    if(c=='#'||c=='~'||c=='T'||c=='N')continue;
    if(c=='C'||c=='L'||c=='M'||c=='P'){g.map=c=='C'?2:c=='L'?3:c=='M'?4:5;g.x=7;g.y=8;continue;}
    if(c=='E'){int i=g.map-2;g.map=0;g.x=doorx[i];g.y=doory[i]+1;continue;}
    if(c=='R'&&!(g.flags&1)){say("BIA: AI, RIVAL!","BORA DUELAR!");
      if(battle(make(rnd(3),6),1)){g.flags|=1;g.money+=200;say("BIA: MANDOU BEM!","PROCURE O MESTRE.");}continue;}
    g.x=x;g.y=y;
    if(c=='g'&&rnd(8)==0){say("UM ENCANTADO APARECEU!","");battle(make(3+rnd(4),2+rnd(4)),0);}
  }}
