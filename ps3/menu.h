#ifndef MENU_H
#define MENU_H
#include <stdint.h>
#include "catalog.h"
enum Mode { ARCADE, VERSUS, TEAM_ARCADE, TEAM_VS, COOP, SURVIVAL, SURV_COOP,
            TRAINING, WATCH, OPTIONS, EXIT_GAME };
enum Screen { HOME, RULES, PICK, STAGE, READY, SETTINGS, MAPPING, TEST_PAD, EXIT_CONFIRM, FIGHT };
// Each fighter is read in eight steps, with input and audio between reads.
enum LoadPhase { LOAD_CAMERA, LOAD_P1, LOAD_P2, LOAD_STAGE, LOAD_START, LOAD_COUNT };
enum { LOAD_TICKS=24, ACTOR_STEPS=8, STEP_TICKS=LOAD_TICKS/ACTOR_STEPS };
enum Key { UP=1, DOWN=2, LEFT=4, RIGHT=8, OK=16, BACK=32, RANDOM=64, HELP=128,
           PREV=256, NEXT=512, FAST_LEFT=1024, FAST_RIGHT=2048, START=4096,
           SELECT=8192, L3=16384, R3=32768 };
enum Setting { DIFF, LIFE, TIME, SPEED, VS_LIFE, LOSE, SOUND, MASTER, MUSIC, EFFECT,
               MOTION, REPEAT, ANALOG, ROUNDS, KID_AURA, MAP1, MAP2, TEST, DEFAULTS, LOAD, SAVE, RETURN };
enum { SINGLE, SIMUL, TURNS };
typedef struct {
    uint8_t value[MAP1], map[2][8];
} Settings;
typedef struct {
    int screen,mode,row,player,side,team[2],count[2],filled[2],picks[2][4],cursor[2],page[2];
    int stage,training,infinitePower,regen,watch,help,status,quit;
    int loadNext,loadSlot;
    const char *loadDetail; // static labels only, never pointers into scratch memory
    unsigned seed;
    Settings cfg;
} Menu;
void defaults(Settings *);
int valid(const Settings *);
int move_menu(Menu *, int);
int member_count(const Menu *,int);
int playable(int index);
int cpu_opponent(int);
int control_owner(const Menu *);
int settings_file(Settings *,const char *,int);
extern const char *modes[], *buttons[], *setting_names[];
extern const int limit[];
#endif
