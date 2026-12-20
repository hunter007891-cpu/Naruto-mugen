#pragma once
// The guide reads only the active actor. Do not run scripts or load assets on pause.
enum { GUIDE_ROWS=4 };
// Attack storage order is not button order. Use the same human starter
// records as controller(), ignoring CPU routes and down-only variants.
static inline int guide_slot(const Actor *a,int button,int air) {
    for(int i=0;i<128 && a->rules[i][0];i++) {
        const unsigned char *r=a->rules[i];
        int k=(r[0]>>4)-1;
        if((r[0]&15) || r[5] || !(r[1]&(1<<button)) || (r[2]&48)==32) continue;
        if((r[2]&3) && (r[2]&3)!=air+1) continue;
        if(k>=0 && k<13 && a->motion.attack[k]>0) return k;
    }
    int k=air?10+button:button;
    return a->motion.attack[k]>0?k:-1;
}
static inline int guide_count(const Actor *a) {
    int count=0;
    if(a->cmd.used) {
        for(int i=0;i<a->cmd.used;i++) count+=a->cmd.rules[i].slot>=0;
        return count;
    }
    for(int j=0;j<6;j++) if(guide_slot(a,j%3,j/3)>=0) count++;
    for(int i=0;i<a->book.count;i++) {
        int k=a->book.list[i].key;
        if(k<=11 || k>24) count++;
    }
    for(int b=0;b<3;b++) {
        int k=guide_slot(a,b,0);
        if(k>=0) for(int j=0;j<3;j++) if(a->motion.script[k].link[j]&255) count++;
    }
    return count;
}
static inline int guide_pages(const Actor *a) {
    int n=guide_count(a);
    return n?(n+GUIDE_ROWS-1)/GUIDE_ROWS:1;
}
