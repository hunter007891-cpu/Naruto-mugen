#define STBI_ONLY_JPEG
#define STBI_NO_SIMD
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
int photo(const char *file,unsigned *dst,int w,int h) {
    int x,y,n;
    unsigned char *data=stbi_load(file,&x,&y,&n,3);
    if(!data) return 0;
    if(x==w && y==h) {
        for(int i=0;i<w*h;i++) dst[i]=data[i*3]<<16|data[i*3+1]<<8|data[i*3+2];
    }
    stbi_image_free(data);
    return x==w && y==h;
}

// The strips are contiguous JPEG streams, each preceded by four quotes.
int winner_strip(const char *file,int id,unsigned *dst,char quotes[4][3][74]) {
    FILE *f=fopen(file,"rb");
    if(!f) return 0;
    unsigned offset[2];
    int ok=id>=0 && id<134 && !fseek(f,id*8,SEEK_SET) && fread(offset,8,1,f)==1 &&
        !fseek(f,offset[0],SEEK_SET) && fread(quotes,74,12,f)==12;
    int x,y,n;
    unsigned char *data=ok?stbi_load_from_file(f,&x,&y,&n,3):NULL;
    fclose(f);
    if(!data) return 0;
    if(x==832 && y==163)
        for(int i=0;i<x*y;i++) dst[i]=data[i*3]<<16|data[i*3+1]<<8|data[i*3+2];
    stbi_image_free(data);
    return x==832 && y==163;
}
