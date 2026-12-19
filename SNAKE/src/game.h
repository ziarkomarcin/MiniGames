#pragma once
#include <stdint.h>
#include <string.h>

struct Game {
    enum { W=29,H=14,N=W*H };
    enum Result { Moving, Wall, Block, Bite, Won };
    int mode, length, dir, queued, food;
    uint16_t body[N];
    bool occupied[N], rock[N];
    int points() const { return (length-4)*10; }
    void reset(int m) {
        mode=m; length=4; queued=dir=0;
        memset(occupied,0,sizeof occupied);
        memset(rock,0,sizeof rock);
        for(int i=0;i<4;i++){
            body[i]=7*W+13-i;
            occupied[body[i]]=true;
        }
        if(m>=2){
            for(int x=10;x<=18;x++) rock[3*W+x]=rock[10*W+x]=true;
            for(int y=5;y<=8;y++) rock[y*W+5]=rock[y*W+23]=true;
        }
        food=7*W+18;
    }
    void turn(int d) {
        if(queued==dir && d>=0 && d<4 && d!=(dir+2)%4) queued=d;
    }
    int spawn(uint32_t random) const {
        int count=0;
        for(int i=0;i<N;i++) if(!occupied[i]&&!rock[i]) ++count;
        if(!count) return -1;
        int target=random%count;
        for(int i=0;i<N;i++) if(!occupied[i]&&!rock[i]&&target--==0) return i;
        return -1;
    }
    Result step(uint32_t random) {
        dir=queued;
        int x=body[0]%W+(dir==0)-(dir==2);
        int y=body[0]/W+(dir==1)-(dir==3);
        if((mode&1) && (x<0||x>=W||y<0||y>=H)) return Wall;
        int next=((y+H)%H)*W+(x+W)%W;
        if(rock[next]) return Block;
        bool eat=next==food;
        int tail=body[length-1];
        if(occupied[next] && (eat||next!=tail)) return Bite;
        if(eat) ++length;
        else occupied[tail]=false;
        memmove(body+1,body,(length-1)*sizeof(body[0]));
        body[0]=next; occupied[next]=true;
        if(eat && (food=spawn(random))<0) return Won;
        return Moving;
    }
};
