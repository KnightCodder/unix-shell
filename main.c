#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include "def.h"
#include <unistd.h>

void startingPrefix()
{
    fflush(stdout);
    char *cwd=getcwd(NULL,0);
    printf("\rshell:~%s$ ",cwd);
}

char* inpBuf;
size_t inpBufLen;
size_t inpBufCap;

int takeinput()
{
    inpBuf=NULL;
    inpBufLen=0;
    errno=0;
    inpBufLen=getline(&inpBuf,&inpBufCap,stdin);
    if (inpBufLen==-1)
    {
        if (errno==ENOMEM)
        {
            printf("unable to take input\n");
            return -1;
        }
        return -2; //ctrl+d
    }
    return 0;
}

void freespace()
{
    free(inpBuf);
}

void exiterr()
{
    freespace();
    exit(1);
}

extern int command(int l,int r);

int exitnow=0;

int main(int argc, char** argv)
{
    while(exitnow==0)
    {
        startingPrefix();

        int r=takeinput();
        if (r==-1) exiterr();
        if (r==-2) break;

        r=command(0,inpBufLen-1);

        if (r==EXIT)break;
        else if (r==INVALID)
        {
            printf("Invalid command\n");
        }
        else if (r==ERROR)
        {
            perror("error");
        }

        freespace();
    }

    freespace();
    return 0;
}