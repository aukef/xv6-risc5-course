#include "kernel/types.h"
#include "user/user.h"


    int
main(int argc, char *argv[])
{
    if(argc <= 1){
        exit(0);
    }

    int time = atoi(argv[1]);
    // about 10 ticks in a second
    time *= 10;
    if (pause(time) < 0) {
        printf("killed");
        exit(1);
    }

    exit(0);
}
