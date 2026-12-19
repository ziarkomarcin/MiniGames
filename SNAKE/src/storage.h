#pragma once
#include <sys/stat.h>

#ifndef SNAKE_SD_ROOT
#define SNAKE_SD_ROOT "/sdcard"
#endif
#define SNAKE_DIR SNAKE_SD_ROOT "/Projects/MiniGames/SNAKE"
constexpr const char* scorePath = SNAKE_DIR "/scores.csv";

inline bool ensureDirectory(const char* dir){
    struct stat info = {};
    if(stat(dir,&info)==0) return S_ISDIR(info.st_mode);
    return mkdir(dir,0755)==0;
}

inline bool ensureSnakeDirectory(){
    return ensureDirectory(SNAKE_SD_ROOT "/Projects") &&
           ensureDirectory(SNAKE_SD_ROOT "/Projects/MiniGames") &&
           ensureDirectory(SNAKE_DIR);
}
