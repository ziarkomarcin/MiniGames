#pragma once
#include <sys/stat.h>
#include <dirent.h>
#include <cstdio>

#ifndef SNAKE_SD_ROOT
#define SNAKE_SD_ROOT "/sdcard"
#endif
#define PROJECTS_DIR SNAKE_SD_ROOT "/Projects"
#define GAMES_DIR PROJECTS_DIR "/MiniGames"
#define SNAKE_DIR GAMES_DIR "/SNAKE"
constexpr const char* scorePath = SNAKE_DIR "/scores.csv";

inline bool ensureDirectory(const char* path){
    DIR* dir=opendir(path);
    if(!dir){
        if(mkdir(path,0755)!=0) return false;
        dir=opendir(path);
    }
    if(!dir) return false;
    closedir(dir);
    return true;
}

inline const char* prepareScores(){
    if(!ensureDirectory(PROJECTS_DIR)) return "SD: folder Projects";
    if(!ensureDirectory(GAMES_DIR)) return "SD: folder MiniGames";
    if(!ensureDirectory(SNAKE_DIR)) return "SD: folder SNAKE";
    FILE* f=fopen(scorePath,"a");
    if(!f) return "SD: otwarcie scores.csv";
    if(fclose(f)!=0) return "SD: zapis scores.csv";
    return nullptr;
}
