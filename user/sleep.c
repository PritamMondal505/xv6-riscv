#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    if(argc ==1)
    {
        fprintf(2, "Usage: sleep <ticks>\n");
        exit(1);
    }
    int i=0;
    while(argv[1][i] != '\0')
    {
        if(argv[1][i] < '0' || argv[1][i] > '9')
        {
            fprintf(2, "Invalid argument\n");
            exit(1);
        }
        i++;
    }
    int seconds = atoi(argv[1]);
    pause(seconds);
    exit(0);
}