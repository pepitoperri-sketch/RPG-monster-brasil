/* ===== ARQUIVO PARA MODIFICAR O JOGO =====
   Use so letras MAIUSCULAS sem acento, numeros, ponto e !
   Cada linha de fala: no maximo 29 letras. */

/* REGRAS */
#define DINHEIRO_INICIAL 200
#define REDES_INICIAIS 5
#define ACARAJES_INICIAIS 2
#define NIVEL_INICIAL 5
#define NIVEL_EVOLUCAO 9
#define CHANCE_ENCONTRO 8   /* 1 em 8 passos no mato */
#define NIVEL_SELVAGEM 2    /* vai de 2 a 5 */
#define NIVEL_RIVAL 6
#define PRECO_LOJA 100

/* CRIATURAS: nome, tipo, hp, ataque, cor (0 a 31), desenho 8x8
   A ordem importa: 0-2 iniciais, 3-6 selvagens, 7-8 evolucoes de 0 e 1 */
static const Sp sp[]={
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
/* MAPAS 15x10 (mantenha o tamanho)
   # predio, ~ mar, T arvore, g mato, N pessoa, R rival, E saida
   portas: C cura, L loja, M casa, P ginasio
   Ao mover uma porta, atualize doorx e doory. */
static const char*maps[6][10]={
{"TTTTTTTTTTTTTTT","T###..###..###T","T#C#..#L#..#M#T","T.............T","T.....N........",
 "T.............T","T..###........T","T..#P#........T","T.............T","~~~~~~~~~~~~~~~"},
{"TTTTTTTTTTTTTTT","Tgggg..gggggTTT","Tgggg..gggggggT","TTT.......ggggT","....ggg........",
 "TggggggTT..R..T","TggggggTT.....T","Tgg....gggggggT","Tgg....gggggggT","TTTTTTTTTTTTTTT"},
#define SALA {"###############","#.............#","#......N......#","#.............#","#.............#",\
 "#.............#","#.............#","#.............#","#.............#","#######E#######"}
SALA,SALA,SALA,SALA};
static const int doorx[4]={2,8,12,4},doory[4]={2,2,2,7};
