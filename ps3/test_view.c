#include "view.h"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
static uint32_t pixels[W*H];
static void save(const char *name) {
    FILE *out=fopen(name,"wb");assert(out);
    for(int i=0;i<W*H;i++) {
        putc(pixels[i]>>16,out);putc(pixels[i]>>8,out);putc(pixels[i],out);
    }
    assert(!fclose(out));
}
int main(void) {
    // Inspect the converted data on a little-endian host via the independent
    // Python checks instead. This test only runs with native big endian data.
    uint32_t one=1;
    if(*(unsigned char *)&one) return 77;
    assert(init_view());
    int pads[2]={0};
    Menu m={0};
    defaults(&m.cfg);
    int frames=0;
    while(animate_intro(pixels)) frames++;
    assert(frames==44);
    assert(start_reveal());
    frames=0;
    while(animate_intro(pixels)) frames++;
    assert(frames==34);
    for(int i=0;i<11;i++) {
        m.mode=i;m.screen=HOME;
        render(pixels,&m,30,pads,1);
        move_menu(&m,OK); render(pixels,&m,30,pads,1);
    }
    save("screen.rgb");
    close_view();
}
