#include <stdlib.h>

void pushvs(char*** argv, char* s, int*cap, int*size)
{
    if ((*size) >= (*cap)-1)
    {
        *argv = realloc(*argv, ((*cap)*2)*sizeof(char*));
        (*cap)*=2;
    }
    (*argv)[*size]=s;
    (*size)++;
    (*argv)[*size]=0;
}

void destvs(char** argv)
{
    int i=0;
    if (argv==NULL)return;
    while (argv[i] != NULL) free(argv[i++]);
    free(argv);
}

void pushs(char** arg, char c, int*cap, int*size)
{
    if ((*size) >= (*cap)-1)
    {
        *arg = realloc(*arg, ((*cap)*2)*sizeof(char));
        (*cap)*=2;
    }
    (*arg)[*size]=c;
    (*size)++;
    (*arg)[*size]=0;
}
