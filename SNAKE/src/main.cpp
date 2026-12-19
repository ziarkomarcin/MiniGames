#include <algorithm>
#include <esp_sleep.h>
#include <nvs.h>
#include <M5Cardputer.h>
#include <esp_vfs_fat.h>
#include <driver/sdspi_host.h>
#include <sdmmc_cmd.h>
#include "storage.h"
#include "game.h"
#include "scores.h"

Game game;
Scores scores;
Entry player={};
bool storageReady=false;
const char* sdError="SD: sprawdzanie...";
char mountMessage[32];
sdmmc_card_t* card=nullptr;
int busId=-1;

void closeSD(){
    storageReady=false;
    if(card){
        esp_vfs_fat_sdcard_unmount("/sdcard",card);
        card=nullptr;
    }
    if(busId>=0 && spi_bus_free(static_cast<spi_host_device_t>(busId))==ESP_OK)
        busId=-1;
}

bool startSD(int freq){
    pinMode(12,OUTPUT);
    digitalWrite(12,HIGH);
    delay(60);
    if(busId<0){
        spi_bus_config_t b={};
        b.mosi_io_num=14;b.miso_io_num=39;b.sclk_io_num=40;
        b.quadwp_io_num=b.quadhd_io_num=-1;b.max_transfer_sz=4096;
        for(auto id:{SPI2_HOST,SPI3_HOST})
            if(spi_bus_initialize(id,&b,SPI_DMA_CH_AUTO)==ESP_OK){busId=id;break;}
        if(busId<0){sdError="SD: blad SPI";return false;}
    }
    sdmmc_host_t host=SDSPI_HOST_DEFAULT();
    host.slot=busId;
    sdspi_device_config_t dev=SDSPI_DEVICE_CONFIG_DEFAULT();
    dev.host_id=static_cast<spi_host_device_t>(busId);dev.gpio_cs=GPIO_NUM_12;
    esp_vfs_fat_sdmmc_mount_config_t opts={};
    opts.max_files=3; opts.format_if_mount_failed=false;
    host.max_freq_khz=freq;
    sdmmc_card_t* found=nullptr;
    esp_err_t err=esp_vfs_fat_sdspi_mount("/sdcard",&host,&dev,&opts,&found);
    if(err!=ESP_OK){
        snprintf(mountMessage,sizeof mountMessage,"SD: montowanie 0x%X",unsigned(err));
        sdError=mountMessage;
        return false;
    }
    card=found;
    return true;
}

bool mountSD(){
    // Retry a stale mount once, without reinitializing the display bus.
    for(int freq:{1000,4000}){
        if(card || startSD(freq)){
            sdError=prepareScores();
            if(!sdError){
                Scores loaded;
                if(loaded.readFile(scorePath)){
                    scores=loaded;
                    storageReady=true;
                    return true;
                }
                sdError="SD: odczyt scores.csv";
            }
        }
        closeSD();
        if(freq==1000) delay(250);
    }
    return false;
}

M5Canvas screen(&M5Cardputer.Display);
constexpr uint16_t bg=0x08e4, lime=0xbfe9, mint=0x4f54, pale=0xefde,
                   dim=0x95d6, coral=0xfc89, panel=0x11a7;
const char* modes[]={"Przejscia","Sciany","Przejscia + bloki","Sciany + bloki"};
enum Page {Home,Modes,Playing,Pause,Name,Ranking};
Page page=Home;
int menu=0,mode=0;
uint32_t lastTick;
bool failed=false,dirty=true;
Game::Result result;
void label(int x,int y,const char* s,uint16_t color,int scale=1){
    screen.setTextSize(scale);screen.setTextColor(color);screen.setCursor(x,y);screen.print(s);
}
void center(int y,const char* s,uint16_t color,int scale=1){
    label(120-3*scale*strlen(s),y,s,color,scale);
}
void choice(int y,const char* s,bool selected){
    screen.fillRoundRect(10,y,220,20,4,selected?lime:panel);
    center(y+3,s,selected?bg:pale,2);
}
void board(){
    char buf[40];
    snprintf(buf,sizeof buf,"T%d    %04d pkt",mode+1,game.points());
    label(5,3,buf,lime);label(157,3,"SPACJA  pauza",dim);
    if(mode&1) screen.drawRect(2,16,236,116,coral);
    else for(int i=0;i<232;i+=8){
        screen.drawFastHLine(4+i,16,4,mint);screen.drawFastHLine(4+i,131,4,mint);
        if(i<112){screen.drawFastVLine(2,18+i,4,mint);screen.drawFastVLine(237,18+i,4,mint);}
    }
    for(int i=0;i<Game::N;i++){
        int x=4+i%Game::W*8,y=18+i/Game::W*8;
        if(game.rock[i]) screen.fillRect(x,y,7,7,dim);
        else if(i==game.food){
            screen.fillCircle(x+3,y+4,3,coral);screen.drawFastHLine(x+4,y,3,lime);
        } else if(game.occupied[i]){
            bool head=i==game.body[0];
            screen.fillRoundRect(x,y,7,7,2,head?lime:mint);
            if(head) for(int j:{1,5}){
                int dx[]={5,j,1,j},dy[]={j,5,j,1};
                screen.drawPixel(x+dx[game.dir],y+dy[game.dir],bg);
            }
        }
    }
}
void draw(){
    char buf[48];screen.fillScreen(bg);
    switch(page){
    case Home:
        center(8,"My Snake Game",lime,2);
        label(193,29,"v0.1.5",dim);
        for(int i=0;i<7;i++) screen.fillRoundRect(88+i*8,29,7,7,2,i==6?lime:mint);
        screen.drawPixel(141,31,bg);screen.fillCircle(153,32,3,coral);
        choice(43,"GRAJ",menu==0);choice(67,"WYNIKI",menu==1);
        choice(91,"WYJDZ Z GRY",menu==2);
        center(120,storageReady?"W/S  wybor    ENTER  OK":sdError,storageReady?dim:coral);
        break;
    case Modes:
        center(4,"WYBIERZ TRYB",mint,2);
        for(int i=0;i<4;i++) choice(25+i*23,modes[i],i==mode);
        center(122,"W/S  wybor    ENTER  graj    ESC  wroc",dim);break;
    case Pause:case Playing:
        board();
        if(page==Pause){
            screen.fillRoundRect(20,42,200,60,6,panel);
            center(52,"PAUZA",lime,2);center(81,"SPACJA  wznow    ESC  menu",pale);
        }
        break;
    case Name:{
        const char* cause[]={"","Sciana","Przeszkoda","Wlasny ogon","Pelna plansza"};
        center(7,result==Game::Won?"WYGRANA":"KONIEC GRY",lime,2);
        snprintf(buf,sizeof buf,"%s  /  %d pkt",cause[result],game.points());
        center(31,buf,pale);center(48,"WPISZ NICK",mint);
        screen.fillRoundRect(22,61,196,26,4,panel);
        snprintf(buf,sizeof buf,"%s_",player.name);center(67,buf,pale,2);
        center(96,failed?sdError:"Pusty nick = GOSC",failed?coral:dim);
        center(119,failed?"ENTER  ponow     ESC  pomin":"ENTER  zapisz     ESC  pomin",pale);break;
    }
    case Ranking:
        snprintf(buf,sizeof buf,"WYNIKI  %d/4",mode+1);center(5,buf,lime,2);
        center(26,modes[mode],mint);
        for(int i=0;i<5;i++){
            Entry &e=scores.rows[mode][i];
            if(!e.name[0]){if(!i) center(65,storageReady?"Brak wynikow":sdError,dim);break;}
            snprintf(buf,sizeof buf,"%d %-12s %4d",i+1,e.name,e.points);
            center(39+i*16,buf,i? pale:lime,2);
        }
        center(123,"A/D  tryb    ENTER / ESC  menu",dim);break;
    }
    screen.pushSprite(0,0);dirty=false;
}
uint64_t previous=0;
uint64_t keys(){
    uint64_t bits=0;
    for(auto k:M5Cardputer.Keyboard.keyList()) bits|=1ULL<<(14*k.y+k.x);
    return bits;
}
// Launcher intercepts a deep-sleep wake. A software reset boots the OTA app.
void quitGame(){
    uint8_t bootToApp=1, disableWake=0;
    nvs_handle_t config;
    if(nvs_open("launcher",NVS_READONLY,&config)==ESP_OK){
        nvs_get_u8(config,"bootToApp",&bootToApp);
        nvs_get_u8(config,"DDLB",&disableWake);
        nvs_close(config);
    }
    const bool sleepReady=!disableWake && esp_sleep_enable_timer_wakeup(300000ULL)==ESP_OK;
    screen.fillScreen(bg);
    center(20,"M5 LAUNCHER",lime,2);
    if(!sleepReady){
        center(50,"Wylacz i wlacz Cardputera",pale);
        center(67,"Na logo Launchera wcisnij ENTER",mint);
        center(87,"CFG > DeepSleep starts Launcher",dim);
        center(112,"ESC  wroc do gry",pale);
    }else if(bootToApp){
        center(55,"Na logo Launchera",pale,2);
        center(77,"wcisnij ENTER",mint,2);
        center(112,"Auto: CFG > Boot to Launcher",dim);
    }else{
        center(64,"Powrot do menu",mint,2);
    }
    screen.pushSprite(0,0);
    // Keep the menu selection and Fn+Esc from leaking into the boot screen.
    do{delay(15);M5Cardputer.update();}while(keys());
    if(!sleepReady){
        do{delay(15);M5Cardputer.update();}while(!(keys()&1ULL));
        do{delay(15);M5Cardputer.update();}while(keys());
        previous=0;
        lastTick=millis();
        dirty=true;
        return;
    }
    closeSD();
    delay(bootToApp?1800:350);
    M5Cardputer.Display.setBrightness(0);
    esp_deep_sleep_start();
}
void handle(int k,bool shift){
    bool enter=k==41,esc=k==0,space=k==55;
    int d=k==32||k==54?0:k==31||k==53?1:k==30||k==52?2:k==16||k==39?3:-1;
    int move=d<0?0:d<2?1:-1;
    dirty=true;
    switch(page){
    case Home:
        menu=(menu+move+3)%3;
        if(enter){
            if(menu==2) quitGame();
            else if(menu==1){mountSD();page=Ranking;}
            else page=Modes;
        }
        break;
    case Modes:
        mode=(mode+move+4)%4;
        if(esc) page=Home;
        if(enter){game.reset(mode);page=Playing;lastTick=millis();}
        break;
    case Playing:
        if(space||esc) page=Pause;
        else game.turn(d);
        break;
    case Pause:
        if(esc){menu=0;page=Home;}
        if(space||enter){lastTick=millis();page=Playing;}
        break;
    case Ranking:
        mode=(mode+move+4)%4;
        if(enter||esc){menu=0;page=Home;}
        break;
    case Name:{
        size_t n=strlen(player.name);
        if(esc){menu=0;page=Home;}
        else if(enter){
            Entry e=player;
            if(!n) strcpy(e.name,"GOSC");
            if(mountSD()&&scores.save(scorePath,mode,e)) page=Ranking;
            else {
                if(storageReady){sdError="SD: zapis scores.csv";closeSD();}
                failed=true;
            }
        }else if(k==13&&n) player.name[n-1]=0;
        else if(n<12){
            char c=_key_value_map[k/14][k%14].value_first;
            if(shift&&c=='-') c='_';
            if(shift&&c>='a'&&c<='z') c-=32;
            if(isalnum((unsigned char)c)||c=='-'||c=='_') player.name[n]=c;
        }
        break;
    }
    }
}
void setup(){
    auto cfg=M5.config();M5Cardputer.begin(cfg,true);
    if(M5Cardputer.Display.width()<M5Cardputer.Display.height()) M5Cardputer.Display.setRotation(0);
    screen.setColorDepth(16);screen.createSprite(240,135);
    screen.setTextWrap(false);draw();delay(300);mountSD();M5Cardputer.update();previous=keys();draw();
}
void loop(){
    M5Cardputer.update();
    uint64_t now=keys(),pressed=now&~previous;previous=now;
    if((now&1)&&(now&(1ULL<<28))){quitGame();return;}
    pressed&=~((1ULL<<29)|(1ULL<<28));
    if(pressed) handle(__builtin_ctzll(pressed),now&(1ULL<<29));
    if(page==Playing && millis()-lastTick>=uint32_t(180-std::min(95,game.points()/3))){
        lastTick=millis();result=game.step(esp_random());dirty=true;
        if(result!=Game::Moving){page=Name;player={};player.points=game.points();failed=false;}
    }
    if(dirty) draw();
    delay(5);
}
