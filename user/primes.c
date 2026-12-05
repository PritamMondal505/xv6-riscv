#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void sieve(int r)
{
    
    int fd[2];
    pipe(fd);
    int x=-1;
    int div;
    int p=getpid();
    read(r,&x,4);
    if(x==-1)
    return;
    printf("prime %d PID: %d\n",x,p);
    div=x;
    int pid=fork();
    if(pid!=0)
    {
        close(fd[0]);
        while(read(r,&x,4))
    {
        if(x%div!=0)
        write(fd[1],&x,4);
    }
    close(fd[1]);
}
    if(pid!=0)
    {
        close(r);
        wait(0);
        exit(0);
    }
    else
{
    close(fd[1]);
    close(r);
    sieve(fd[0]);
    exit(0);
}
}

int main()
{
    int i;
    int fd[2];
    pipe(fd);
    
    for(i=2;i<=35;i++)
    {
        write(fd[1],&i,4);
    } 
    close(fd[1]);
    sieve(fd[0]);
    close(fd[0]);
    exit(0);
}