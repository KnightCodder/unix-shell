#include <stdio.h>
#include "def.h"
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

extern char *inpBuf;

extern void destvs(char **argv);

int singleCMD(char **argv)
{
    // int i=0;
    // while (argv[i]!=NULL)
    // {
    //     printf("%dth: %s\n",i,argv[i]);
    //     i++;
    // }

    if (argv == NULL || argv[0] == NULL)
        return EMPTY;
    if (strcmp(argv[0], "exit") == 0)
    {
        if (argv[1] == NULL)
            return EXIT;
        else
            return INVALID;
    }
    else if (strcmp(argv[0], "cd") == 0)
    {
        if (argv[2] != NULL)
            return INVALID;
        if (chdir(argv[1]) == 0)
        {
            return SUCCESS;
        }
        else
        {
            return ERROR;
        }
    }
    else if (strcmp(argv[0], "export") == 0)
    {
    }
    else if (strcmp(argv[0], "unset") == 0)
    {
    }
    else
    {
        int pid = fork();
        if (pid == 0)
        {
            execvp(argv[0], argv);
            fprintf(stderr, "execvp didn't work");
            return ERROR;
        }
        else if (pid > 0)
        {
            int status;
            if (waitpid(pid, &status, 0) == -1)
            {
                return ERROR;
            }
        }
        else
        {
            fprintf(stderr, "fork didn't work");
            return ERROR;
        }
    }

    return NOTHING;
}

extern void pushvs(char ***argv, char *s, int *cap, int *size);
extern void pushs(char **arg, char c, int *cap, int *size);

char **expression(int l, int r);

int command(int l, int r)
{
    char **argv = expression(l, r);
    int res = singleCMD(argv);
    destvs(argv);
    return res;
}

#define vsarginit(arg, cap, sz)         \
    cap = 100, sz = 0, arg = 0;         \
    arg = malloc(cap * sizeof(char *)); \
    arg[0] = 0;
#define sarginit(arg, cap, sz)        \
    cap = 100, sz = 0, arg = 0;       \
    arg = malloc(cap * sizeof(char)); \
    arg[0] = 0;

char ignoreChar[] = {' ', '\n', '\t'};
int isIgnoreChar(char c)
{
    for (int i = 0; i < sizeof(ignoreChar) / sizeof(char); i++)
    {
        if (c == ignoreChar[i])
            return 1;
    }
    return 0;
}

char **expression(int l, int r)
{
    int vcap, vsz;
    char **argv;
    vsarginit(argv, vcap, vsz)

    int scap,
    ssz;
    char *arg;
    sarginit(arg, scap, ssz)

    for (int i = l; i <= r; i++)
    {
        if (isIgnoreChar(inpBuf[i]))
        {
            if (ssz)
            {
                pushvs(&argv, arg, &vcap, &vsz);
                sarginit(arg, scap, ssz)
            }
        }
        else if (inpBuf[i] == '\'')
        {
            for (i = i + 1; i <= r; i++)
            {
                if (inpBuf[i] == '\'')
                    break;
                pushs(&arg, inpBuf[i], &scap, &ssz);
            }
        }
        else if (inpBuf[i] == '(')
        {
            int j = i, c = 1;
            int blck = 0, blckChr;
            for (i = i + 1; i <= r; i++)
            {
                if (blck)
                {
                    if (inpBuf[i] == blckChr)
                        blck = 0;
                }
                else
                {
                    if (inpBuf[i] == '\'' || inpBuf[i] == '"')
                    {
                        blck = 1;
                        blckChr = inpBuf[i];
                    }
                    if (inpBuf[i] == '(')
                        c++;
                    if (inpBuf[i] == ')')
                        c--;
                    if (c == 0)
                        break;
                }
            }
            if (i > r)
            {
                destvs(argv);
                return NULL;
            }

            int pipefd[2];
            if (pipe(pipefd)==-1)
            {
                return NULL;
            }

            int pid = fork();
            if (pid == 0)
            {
                close(pipefd[1]);
                if (dup2(pipefd[0],STDIN_FILENO)==-1) return NULL;
                close(pipefd[0]);
                char* tmpargv[] = {shell_path,NULL};
                execvp(shell_path, tmpargv);
                fprintf(stderr, "execvp didn't work");
                return NULL;
            }
            else if (pid > 0)
            {
                close(pipefd[0]);
                write(pipefd[1],inpBuf+j+1,i-j-1);
                close(pipefd[1]);
                int status;
                if (waitpid(pid, &status, 0) == -1)
                {
                    return NULL;
                }
            }
            else
            {
                fprintf(stderr, "fork didn't work");
                return NULL;
            }
        }
        else
        {
            pushs(&arg, inpBuf[i], &scap, &ssz);
        }
    }

    return argv;
}
