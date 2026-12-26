#include "fight.c"
#include <assert.h>
int main(void) {
    FILE *bank=fopen("voices.pcm","rb");
    assert(bank);
    Actor *p=game.p;
    int unique=0,empty=0,duplicates=0;
    for(int id=0;id<134;id++) {
        char path[32];
        snprintf(path,sizeof path,"a%d.gz",id);
        gzFile in=gzopen(path,"rb");
        assert(in && gzseek(in,sizeof p->name,SEEK_SET)>=0);
        uint32_t offsets[39];
        U8 bytes[8];
        for(int i=0;i<39;i++) {
            if(i%3==0) assert(gzread(in,bytes,4)==4);
            assert(gzread(in,bytes,8)==8);
            int n=p->length[i]=network32(bytes);
            offsets[i]=network32(bytes+4);
            assert(voice_clip(bank,p,offsets,i));
            if(!n) {empty++;continue;}
            int j=0;
            while(j<i && (offsets[j]!=offsets[i] || p->length[j]!=n)) j++;
            if(j<i) duplicates++; else unique++;
            int16_t ref[8000];
            assert(!fseek(bank,offsets[i],SEEK_SET) && fread(ref,2,n,bank)==n);
            assert(!memcmp(ref,p->clips[i],2*n));
        }
        gzclose(in);
    }
    p->length[0]=8001;
    assert(!voice_clip(bank,p,(uint32_t[39]){0},0));
    fclose(bank);
    printf("134 profiles, %d slot references, %d unique reads, %d reused, %d empty, all bytes equal\n",unique+duplicates+empty,unique,duplicates,empty);
}
