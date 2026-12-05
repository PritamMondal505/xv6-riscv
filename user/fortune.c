#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
    char buf[128];

    int n = fortune(buf, sizeof(buf));

    if(n < 0) {
        printf("fortune failed\n");
        exit(1);
    }

    printf("%s\n", buf);
    exit(0);
}