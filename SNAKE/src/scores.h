#pragma once
#include <cstdio>
#include <cstring>

struct Entry { char name[13]; int points; };
struct Scores {
    Entry rows[4][5]={};
    void insert(int m,Entry e){
        for(int i=0;i<5;i++){
            Entry &slot=rows[m][i];
            if(!slot.name[0]||slot.points<e.points){
                Entry old=slot;slot=e;e=old;
                if(!e.name[0]) break;
            }
        }
    }
    bool readFile(const char* path){
        FILE* file=fopen(path,"r");
        if(!file) return false;
        memset(rows,0,sizeof rows);
        char line[64];
        while(fgets(line,sizeof line,file)){
            Entry e={}; int m;char extra;
            if(sscanf(line,"%1d,%5d,%12[A-Za-z0-9_-] %c",&m,&e.points,e.name,&extra)==3
                &&m>=1&&m<=4&&e.points>=0&&e.points<=4020) insert(m-1,e);
        }
        bool ok=!ferror(file);
        return fclose(file)==0 && ok;
    }
    bool save(const char* path,int mode,Entry e){
        FILE* f=fopen(path,"a");
        if(!f) return false;
        bool ok=fprintf(f,"%d,%d,%s\n",mode+1,e.points,e.name)>0 && fflush(f)==0;
        if(fclose(f)!=0 || !ok) return false;
        insert(mode,e);
        return true;
    }
};
