#pragma once
#include "menu.h"
enum {W=1280,H=720};
int init_view(void);
int start_reveal(void);
int animate_intro(uint32_t *dst);
void render(uint32_t *dst,const Menu *m,unsigned tick,const int *pads,int sound_ok);
void close_view(void);
