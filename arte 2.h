/* arte no estilo GBA: contorno escuro, luz de cima, 3 tons */
#define INK RGB(4,3,7)
static int dir=0,walking=0; /* 0 baixo, 1 cima, 2 esquerda, 3 direita */
static void px(int x,int y,u16 c){if(x>=0&&x<240&&y>=0&&y<160)VRAM[y*240+x]=c;}
static u16 tom(u16 c,int d){int r=(c&31)+d,gr=(c>>5&31)+d,b=(c>>10&31)+(d<0?d/2:d);
  r=r<0?0:r>31?31:r;gr=gr<0?0:gr>31?31:gr;b=b<0?0:b>31?31:b;return RGB(r,gr,b);}
static void panel(int x,int y,int w,int h){
  box(x+2,y,w-4,h,INK);box(x,y+2,w,h-4,INK);box(x+2,y+2,w-4,h-4,RGB(12,17,27));box(x+4,y+4,w-8,h-8,RGB(31,30,27));}

/* criaturas: 8x8 vira 16x16 suavizado (Scale2x) com contorno e sombra */
static int on(int id,int x,int y){return x>=0&&x<8&&y>=0&&y<8&&sp[id].art[y][x]=='X';}
static int fino(int id,int x,int y){if(x<0||y<0||x>15||y>15)return 0;
  int i=x/2,j=y/2,e=on(id,i,j),h=on(id,i+((x&1)?1:-1),j),v=on(id,i,j+((y&1)?1:-1)),
    oh=on(id,i-((x&1)?1:-1),j),ov=on(id,i,j-((y&1)?1:-1));
  return (h==v&&h!=ov&&v!=oh)?h:e;}
static void art(int id,int x,int y,int s){u16 c=sp[id].color;
  for(int j=-1;j<17;j++)for(int i=-1;i<17;i++){u16 k;
    if(fino(id,i,j))k=!fino(id,i,j-2)?tom(c,8):!fino(id,i,j+2)?tom(c,-8):c;
    else if(fino(id,i-1,j)||fino(id,i+1,j)||fino(id,i,j-1)||fino(id,i,j+1))k=INK;
    else continue;
    box(x+i*s,y+j*s,s,s,k);}}

/* personagens 16x16: o contorno, h chapeu, s pele, c camisa, d sombra, p calca */
static const char*frente[16]={"....oooooooo....","...ohhhhhhhho...","..ohhhhhhhhhho..","..ohhhhhhhhhho..",
".oooooooooooooo.","..osssssssssso..","..ossossssosso..","..ossossssosso..","...osssssssso...","..oocccccccco o.",
".osoccccccccoso.",".osodccccccdoso.","..oodddddddddo..","....oppooppo....","....oppo oppo...","....ooo..ooo...."};
static const char*costas[16]={"....oooooooo....","...ohhhhhhhho...","..ohhhhhhhhhho..","..ohhhhhhhhhho..",
"..ohhhhhhhhhho..",".oooooooooooooo.","..osssssssssso..","..osssssssssso..","...osssssssso...","..oocccccccco o.",
".osoccccccccoso.",".osodccccccdoso.","..oodddddddddo..","....oppooppo....","....oppo oppo...","....ooo..ooo...."};
static const char*lado[16]={".....ooooooo....","....ohhhhhhho...","...ohhhhhhhhho..","...ohhhhhhhhho..",
"..oooooooooooo..","...osssssssso...","...osossssssso..","...osossssssso..","....ossssssso...","....occccccco...",
"....occsscdco...","....occsscdco...","....oddddddo....",".....oppppo.....",".....oppppo.....",".....oooooo....."};
static void pessoa(int x,int y,u16 camisa,u16 chapeu,int d,int passo){
  const char**a=d==1?costas:d>1?lado:frente;
  box(x+3,y+14,10,2,RGB(9,11,9));
  for(int j=0;j<16;j++)for(int i=0;i<16&&a[j][i];i++){
    char k=a[j][d==3?15-i:i];
    if(passo&&j>12)k=a[j][15-i];
    u16 c=k=='o'?INK:k=='h'?chapeu:k=='s'?RGB(29,20,13):k=='c'?camisa:k=='d'?tom(camisa,-7):k=='p'?RGB(7,9,18):0;
    if(c)px(x+i,y+j,c);}}

static char em(int x,int y){return (x<0||x>14||y<0||y>9)?'.':maps[g.map][y][x];}
static void chao(int X,int Y){
  for(int j=0;j<16;j++)for(int i=0;i<16;i++){u16 c;
    if(g.map>1){c=(j%8==0||(i+(j/8)*8)%16==0)?RGB(17,10,5):RGB(24,16,8);}
    else if(g.map==0){int w=(j+((i<8)?i:15-i)/2)%8; /* calcada portuguesa */
      c=w<2?RGB(12,12,14):w==2?RGB(22,22,22):RGB(28,27,24);}
    else{int n=((X+i)*13+(Y+j)*7+(X+i)*(Y+j))%29;c=n==0?RGB(20,27,9):n==1?RGB(9,18,6):RGB(13,23,7);}
    px(X+i,Y+j,c);}}

static void tile(int x,int y,char c){int X=x*16,Y=y*16;
  chao(X,Y);
  if(c=='T'){box(X+6,Y+10,4,6,RGB(13,7,3));
    for(int j=0;j<14;j++)for(int i=0;i<16;i++){int dx=2*i-15,dy=2*j-13,r=dx*dx+dy*dy;
      if(r<=256)px(X+i,Y+j,r>190?INK:dx+dy<-9?RGB(12,24,8):dx+dy>9?RGB(2,11,6):RGB(5,17,7));}}
  if(c=='g')for(int k=0;k<4;k++){int a=X+(k&1)*8,b=Y+(k/2)*8;
    for(int i=0;i<4;i++){box(a+i,b+6-i*2,1,i*2+2,RGB(4,15,5));box(a+7-i,b+6-i*2,1,i*2+2,RGB(20,29,9));}}
  if(c=='~'){box(X,Y,16,16,RGB(4,15,25));int f=(frames/24)&7;
    box(X+f,Y+4,6,1,RGB(18,27,31));box(X+8-f,Y+11,6,1,RGB(12,22,30));if(em(x,y-1)!='~')box(X,Y,16,3,RGB(29,26,17));}
  if(c=='#'||c=='C'||c=='L'||c=='M'||c=='P'){
    static const u16 cor[4]={RGB(30,23,7),RGB(9,21,27),RGB(29,13,15),RGB(13,24,13)};
    u16 w=cor[(x/4+y/5)&3];char b=em(x,y+1);
    if(g.map>1){box(X,Y,16,16,RGB(9,13,17));box(X,Y+13,16,3,INK);}
    else if(c=='#'&&(b=='#'||b=='C'||b=='L'||b=='M'||b=='P')){ /* telhado */
      for(int j=0;j<16;j++)for(int i=0;i<16;i++)
        px(X+i,Y+j,j%5==4?RGB(15,4,3):(i+(j/5)*3)%6==0?RGB(19,6,3):j<5?RGB(30,15,7):RGB(26,10,5));
      box(X,Y,16,1,INK);box(X,Y+15,16,1,INK);}
    else{box(X,Y,16,16,w);box(X,Y,16,3,tom(w,-9));box(X,Y+14,16,2,INK);
      if(c=='#'){box(X+3,Y+4,10,9,RGB(31,31,29));box(X+4,Y+5,8,7,RGB(8,16,24));
        box(X+8,Y+5,1,7,RGB(31,31,29));box(X+4,Y+5,3,2,RGB(22,29,31));}}}
  if(c=='C'||c=='L'||c=='M'||c=='P'||c=='E'){
    box(X+2,Y+3,12,13,INK);box(X+3,Y+4,10,12,RGB(17,9,4));box(X+11,Y+10,1,2,RGB(31,27,8));
    if(c!='M'&&c!='E'){char s[2]={c,0};text(X+5,Y+4,s,RGB(31,31,28));}}
  if(c=='N'||c=='R')pessoa(X,Y,c=='R'?RGB(23,5,25):RGB(5,22,20),c=='R'?RGB(8,3,10):RGB(30,28,18),0,0);}

static void cena(void){for(int y=0;y<10;y++)for(int x=0;x<15;x++){char c=maps[g.map][y][x];
    if(c=='R'&&(g.flags&1))c='.';tile(x,y,c);}}
static void heroi(int x,int y,int passo){pessoa(x,y,RGB(31,26,0),RGB(3,20,8),dir,passo);}
static void draw(void){cena();heroi(g.x*16,g.y*16,0);}
/* caminhada suave ate o tile (x,y) */
static void andar(int x,int y){int ox=g.x*16,oy=g.y*16;
  for(int i=1;i<=8;i++){cena();heroi(ox+(x*16-ox)*i/8,oy+(y*16-oy)*i/8,(i/3)&1);present();}
  g.x=x;g.y=y;}
