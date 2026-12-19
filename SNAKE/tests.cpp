#include "src/game.h"
#include <cassert>
#include <cstdio>
#define SNAKE_SD_ROOT "."
#include "src/storage.h"
#include <unistd.h>
#include <cstdlib>
int main(){
    char root[]="/tmp/snake-sd-XXXXXX";
    char original[4096]; assert(getcwd(original,sizeof original));
    assert(mkdtemp(root) && chdir(root)==0);
    assert(!prepareScores());
    assert(!strcmp(scorePath,"./Projects/MiniGames/SNAKE/scores.csv"));
    assert(access("./SNAKE",F_OK)!=0);
    FILE* f=fopen(scorePath,"r"); assert(f && fgetc(f)==EOF); fclose(f);
    f=fopen(scorePath,"a"); assert(f); fputs("1,70,Marcin\n",f); fclose(f);
    assert(!prepareScores());
    f=fopen(scorePath,"r"); char row[32]; assert(f && fgets(row,sizeof row,f));
    assert(!strcmp(row,"1,70,Marcin\n")); fclose(f);
    assert(remove(scorePath)==0 && remove(SNAKE_DIR)==0);
    assert(!prepareScores());
    assert(remove(scorePath)==0 && remove(SNAKE_DIR)==0);
    FILE* conflict=fopen(SNAKE_DIR,"w"); assert(conflict); fclose(conflict);
    assert(!strcmp(prepareScores(),"SD: folder SNAKE"));
    assert(remove(SNAKE_DIR)==0 && remove(GAMES_DIR)==0 && remove(PROJECTS_DIR)==0);
    assert(chdir(original)==0 && remove(root)==0);
    Game g;
    for(int m=0;m<4;m++){
        for(int d=0;d<4;d++){
            g.reset(m);
            int edges[]={28,13*29,0,0}, targets[]={0,0,28,13*29};
            g.body[0]=edges[d];g.queued=d;
            assert(g.step(0)==((m&1)?Game::Wall:Game::Moving));
            if(!(m&1)) assert(g.body[0]==targets[d]);
        }
        g.reset(m);g.turn(2);assert(g.queued==0);
        for(int i=0;i<5;i++) assert(g.step(7)==Game::Moving);
        assert(g.points()==10 && g.length==5);
        for(int i=0;i<500;i++){int p=g.spawn(i);assert(!g.occupied[p]&&!g.rock[p]);}
        g.reset(m);g.turn(3);
        for(int i=0;i<3;i++) assert(g.step(1)==Game::Moving);
        assert(g.step(1)==(m>=2?Game::Block:Game::Moving));
    }
    g.reset(0);g.food=g.body[0]+1;g.step(1);
    g.turn(1);g.step(1);g.turn(2);g.step(1);g.turn(3);assert(g.step(1)==Game::Bite);
    g.reset(0);g.turn(1);g.step(1);g.turn(2);g.step(1);g.turn(3);assert(g.step(1)==Game::Moving);
    g.reset(0);memset(g.occupied,1,sizeof g.occupied);g.occupied[g.food=g.body[0]+1]=false;
    assert(g.step(1)==Game::Won);
    puts("Game tests passed");
}
#include "src/scores.h"
#include <cstdlib>
struct CheckScores {
    CheckScores(){
        char path[]="/tmp/snake-XXXXXX";
        FILE* f=fdopen(mkstemp(path),"w"); assert(f);
        fputs("corrupt\n9,300,Invalid\n",f);fclose(f);
        Scores a,b;
        for(int i=0;i<8;i++) assert(a.save(path,2,{"player",10*i}));
        assert(a.save(path,1,{"ABC_123-xy",0}));
        b.readFile(path);remove(path);
        assert(!b.rows[0][0].name[0] && !strcmp(b.rows[1][0].name,"ABC_123-xy"));
        assert(b.rows[2][0].points==70 && b.rows[2][4].points==30);
    }
} checkScores;
