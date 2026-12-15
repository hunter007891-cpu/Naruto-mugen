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
