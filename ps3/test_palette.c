#include "sff.h"
#include <assert.h>
int main(void) {
    // Synthetic SFF 2.01, indexed raw pixels. Entry 246 is transparent.
    U8 bytes[128+1024+4]={0};
    memcpy(bytes,"ElecbyteSpr",11);
    bytes[15]=2;bytes[13]=1;
    bytes[36]=80;bytes[40]=1;bytes[44]=108;bytes[48]=1;bytes[52]=128;
    bytes[84]=4;bytes[86]=1;bytes[95]=8;
    bytes[97]=4;bytes[100]=4;bytes[121]=4;
    bytes[128+4]=255;bytes[128+7]=255;
    bytes[128+9]=255;bytes[128+11]=100;
    bytes[128+246*4+1]=64;bytes[128+246*4+2]=128;
    bytes[1152]=246;bytes[1153]=1;bytes[1154]=2;bytes[1155]=0;
    for(int iteration=0;iteration<3;iteration++) {
        if(iteration==1) bytes[13]=0;
        if(iteration==2) {bytes[13]=1;bytes[135]=bytes[139]=0;}
        FILE *fp=tmpfile();
        assert(fp && fwrite(bytes,1,sizeof bytes,fp)==sizeof bytes);
        assert(sff_index(fp));
        sprites.file=fp;
        int w,h;
        assert(decode_sprite(0,&w,&h) && w==4 && h==1);
        assert(rgba[0]==(iteration?0x004080ffu:0));
        assert(rgba[1]==0xff0000ffu && rgba[2]==(iteration?0x00ff00ffu:0x00ff0064u) && !rgba[3]);
        sff_close();
    }
    puts("SFF 2.01 transparent index 246, partial alpha and legacy reserved byte OK");
}
