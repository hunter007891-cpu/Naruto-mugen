#pragma once
// The guide reads only the active actor. Do not run scripts or load assets on pause.
enum { GUIDE_ROWS=4 };
static inline int guide_count(const Actor *a) {
    int count=0;
    if(a->cmd.used) {
        for(int i=0;i<a->cmd.used;i++) count+=a->cmd.rules[i].slot>=0;
        return count;
    }
    for(int j=0;j<13;j++) if(a->motion.attack[j]>0 && (j<3 || j>=10)) count++;
    for(int i=0;i<a->book.count;i++) {
        int k=a->book.list[i].key;
        if(k<=11 || k>24) count++;
    }
    for(int k=0;k<3;k++) for(int j=0;j<3;j++)
        if(a->motion.script[k].link[j]&255) count++;
    return count;
}
static inline int guide_pages(const Actor *a) {
    int n=guide_count(a);
    return n?(n+GUIDE_ROWS-1)/GUIDE_ROWS:1;
}
