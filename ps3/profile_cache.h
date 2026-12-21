#pragma once
#include "bank_ids.h"
// CRC is a cache key, not a security boundary. Never trust filenames or DEF
// names to identify a fighter. Recheck the content on every fight load.
static int source_crc(const char *path,uLong *sum,int header) {
    FILE *f=fopen(path,"rb");
    if(!f) return 0;
    long size;
    if(fseek(f,0,SEEK_END) || (size=ftell(f))<0 || size>256*1024*1024 || fseek(f,0,SEEK_SET)) {
        fclose(f);return 0;
    }
    U8 len[4]={size>>24,size>>16,size>>8,size};
    if(header) *sum=crc32(*sum,len,4);
    while(size) {
        unsigned n=size>65536?65536:(unsigned)size;
        if(fread(packed,1,n,f)!=n) {fclose(f);return 0;}
        *sum=crc32(*sum,packed,n);size-=n;
    }
    fclose(f);return 1;
}
static int cached_profile(const char *path) {
    Def d;U8 index[134*8];uLong tag=0,sum=0;
    FILE *f=fopen(ROOT "profiles.bin","rb");
    if(!f) return -1;
    int ok=fread(index,1,sizeof index,f)==sizeof index;
    fclose(f);
    if(!ok || crc32(0,index,sizeof index)!=profileCRC || !source_crc(path,&tag,0)) return -1;
    int found=0;
    for(int i=0;i<134;i++) if(network32(index+8*i)==tag) found++;
    if(!found || !universal_def(path,&d,NULL) || !source_crc(path,&sum,1)) return -1;
    const char *refs[30]={d.cmd,d.air,d.sprite,d.sound};
    for(int i=0;i<d.count;i++) refs[i+4]=d.states[i];
    refs[4+d.count]=d.common;refs[5+d.count]=d.pal;
    for(int i=0;i<6+d.count;i++) {
        char file[384];
        int exists=i==4+d.count?common_path(file,path,refs[i]):resolve_def(file,path,refs[i]);
        if(!exists) {
            if(i<4+d.count && i!=3) return -1;
            sum=crc32(sum,(const U8 *)"\0\0\0\0",4);
        } else if(!source_crc(file,&sum,1)) return -1;
    }
    int id=-1;
    for(int i=0;i<134;i++) if(network32(index+8*i)==tag && network32(index+8*i+4)==sum) {
        if(id>=0) return -1;
        id=i;
    }
    return id;
}
