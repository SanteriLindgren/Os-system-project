#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 4096

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        return 0;
    }

    char buffer[BUFFER_SIZE];

    for (int i = 1; i < argc; i++)
    {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL)
        {
            printf("my-cat: cannot open file\n");
            exit(1);
        }

        // print as-is without adding extra newlines
        while (fgets(buffer, sizeof(buffer), fp) != NULL)
        {
            printf("%s", buffer);
        }

        fclose(fp);
    }

    return 0;
}