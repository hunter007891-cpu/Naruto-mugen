// Feed DEF paths in selectHD order. Verify a cache hit only for that exact folder.
#include "fight.c"
#include <stdio.h>
#include <string.h>
int main(int argc,char **argv) {
    char path[384];
    int exact=0,n=0;
    while(fgets(path,sizeof path,stdin)) {
        path[strcspn(path,"\r\n")]=0;
        int id=cached_profile(path);
        if(argc==2 && !strcmp(argv[1],"modified"))return id!=-1;
        printf("%d\t%d\t%s\n",n,id,path);
        exact+=id==n++;
    }
    fprintf(stderr,"%d/%d exact source sets\n",exact,n);
    return n!=134 || exact!=n;
}
