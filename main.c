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

size_t *tokensl;
size_t *tokensr;
size_t tokenCount;

char specialChar[] = {0,' ','"',39,'-','+','*','/','<','>','\n','\t'};
int isSpecialChar(char c)
{
    for (int i = 0; i < sizeof(specialChar)/sizeof(char); i++)
    {
        if (c==specialChar[i])return 1;
    }
    return 0;
}

char ignoreChar[] = {' ','\n','\t'};
int isIgnoreChar(char c)
{
    for (int i = 0; i < sizeof(ignoreChar)/sizeof(char); i++)
    {
        if (c==ignoreChar[i])return 1;
    }
    return 0;
}

int tokenizer()
{
    tokensl=NULL;
    tokensr=NULL;
    tokenCount=0;
    if (inpBuf[0]==0)return;
    tokensl=malloc(inpBufLen * sizeof(size_t));
    tokensr=malloc(inpBufLen * sizeof(size_t));

    if (tokensl==NULL || tokensr==NULL)
    {
        printf("malloc failed\n");
        return -1;
    }

    for(int i=0;i<inpBufLen;i++)
    {
        if (inpBuf[i]==0)break;
        if (isIgnoreChar(inpBuf[i]))continue;

        tokensl[tokenCount]=i;
        if (isSpecialChar(inpBuf[i])) tokensr[tokenCount]=i;
        else
        {
            for (;i < inpBufLen; i++)
            {
                if (isSpecialChar(inpBuf[i+1]))
                {
                    tokensr[tokenCount]=i;
                    break;
                }
            }
        }
        tokenCount++;
    }
    return 0;
}

void exiterr()
{
    free(inpBuf);
    free(tokensl);
    free(tokensr);
    exit(0);
}
int main(int argc, char** argv)
{
    while(1)
    {
        startingPrefix();
        int r=takeinput();
        if (r==-1) exiterr();
        
        r=tokenizer();
        if (r==-1) exiterr();


        printf("number of tokens: %ld\n",tokenCount);
        for (int i = 0; i < tokenCount; i++)
        {
            printf("`");
            for (int j = tokensl[i]; j <= tokensr[i]; j++)
            {
                printf("%c",inpBuf[j]);
            }
            printf("`");
            printf(" ");
        }
        printf("\n");

        free(inpBuf);
        free(tokensl);
        free(tokensr);
    }

    return 0;
}