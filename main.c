#include <stdio.h>
#include <errno.h>
#include <stdlib.h>

void startingPrefix()
{
    fflush(stdout);
    printf("\rshell: $ ");
}

char* inpBuf;
size_t inpBufLen;

int takeinput()
{
    inpBuf=NULL;
    inpBufLen=0;
    errno=0;
    ssize_t r=getline(&inpBuf,&inpBufLen,stdin);
    if (r==-1)
    {
        if (errno==ENOMEM)
        {
            printf("unable to take input\n");
            return -1;
        }
    }
    return 0;
}

void exiterr()
{
    free(inpBuf);
    exit(0);
}

int main(int argc, char** argv)
{
    while(1)
    {
        startingPrefix();
        int r=takeinput();
        if (r==-1) exiterr();

        printf("len: %ld\n",inpBufLen);
        for (int i = 0; i < inpBufLen; i++)
        {
            if (inpBuf[i]==0)break;
            printf("%c",inpBuf[i]);
        }

        free(inpBuf);
    }

    return 0;
}