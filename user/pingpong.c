#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main()
{
    int p_to_c[2];
    int c_to_p[2];
    pipe(p_to_c);
    pipe(c_to_p);
    int pid=fork();
    if(pid!=0)
    {
        close(p_to_c[0]);
        close(c_to_p[1]);
        char msg[]="ping";
        write(p_to_c[1],msg,5);
        close(p_to_c[1]);
        read(c_to_p[0],msg,5);
        close(c_to_p[0]);
        pid=getpid();
        printf("parent pid: %d recieved : %s \n",pid,msg);
        exit(0);
    }
    else{
        close(p_to_c[1]);
        close(c_to_p[0]);
        char msg[5];
        read(p_to_c[0],msg,4);
        msg[4]='\0';
        pid=getpid();
        printf("child pid: %d recieved : %s \n",pid,msg);
        close(p_to_c[0]);
        char m[]="pong";
        write(c_to_p[1],m,5);
        close(c_to_p[1]);
        exit(0);
    }
}