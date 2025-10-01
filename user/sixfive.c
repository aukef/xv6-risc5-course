#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"


    void
sixfive(int fd)
{
    int n;

    int num = 0;
    bool ok = true; // implicit separator at start, so start matching
    char ch;

    while((n = read(fd, &ch, sizeof(ch))) > 0) {
        // separator. if we were matching, handle the num. else start matching
        if(strchr("-\r\t\n./,", ch)) {
            if(num>0 && (num%6==0 || num%5==0) ) {
                printf("%d\n", num);
            } else {
                ok = true;
            }
            num = 0;
            // number
        } else if(ok && '0' <= ch && ch <= '9') {
            num = (num*10) + ch-'0';
        } else {
            ok = false;
            num = 0;
        }
    }
    if(n < 0){
        fprintf(2, "sixfive: read error\n");
        exit(1);
    }
    // final number
    if(ok && (num>0 && (num%6==0 || num%5==0))) {
        printf("%d\n", num);
    }
}

    int
main(int argc, char *argv[])
{
    int fd, i;

    if(argc <= 1){
        printf("usage: sixfive <file>\n");
        exit(0);
    }

    for(i = 1; i < argc; i++){
        if((fd = open(argv[i], O_RDONLY)) < 0){
            fprintf(2, "sixfive: cannot open %s\n", argv[i]);
            exit(1);
        }
        sixfive(fd);
        close(fd);
    }
    exit(0);
}
