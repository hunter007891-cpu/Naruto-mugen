#include <stdint.h>
#include <stdlib.h>
#include <string.h>
// Single-threaded JPEG loads only. In battle setup the SFF decompression
// buffer is idle. Borrow it until photo() has copied the final pixels.
static unsigned char *arena;
static size_t capacity,used;
static int borrowed(void *p) {
    return arena && (uintptr_t)p>=(uintptr_t)arena &&
           (uintptr_t)p-(uintptr_t)arena<capacity;
}
static void *image_alloc(size_t n) {
    if(arena) {
        size_t off=(size_t)((16-(((uintptr_t)arena+used)&15))&15);
        if(off<=capacity-used && n<=capacity-used-off) {
            unsigned char *out=arena+used+off;
            used+=n+off;
            return out;
        }
    }
    // Other JPEG formats (e.g. progressive) may need additional storage.
    return malloc(n);
}
static void image_free(void *p) {
    if(!borrowed(p)) free(p);
}
#define STBI_MALLOC(n) image_alloc(n)
#define STBI_FREE(p) image_free(p)
#define STBI_REALLOC_SIZED(p,old,n) image_resize(p,old,n)
static inline void *image_resize(void *p,size_t old,size_t n) {
    if(!borrowed(p)) return realloc(p,n);
    void *out=image_alloc(n);
    if(out) memcpy(out,p,old<n?old:n);
    return out;
}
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

int stage_photo(const char *file,unsigned *dst,int w,int h,unsigned char *space,size_t size) {
    int x,y,channels;
    if(!file || !dst || !space || !size || !stbi_info(file,&x,&y,&channels) ||
       x!=w || y!=h) return 0;
    arena=space;capacity=size;used=0;
    int ok=photo(file,dst,w,h);
    arena=NULL;capacity=0;
    return ok;
}
