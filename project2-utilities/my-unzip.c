#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("my-unzip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++)
    {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL)
        {
            printf("my-unzip: cannot open file\n");
            exit(1);
        }

        int32_t count;
        char ch;

        // read 5-byte RLE pairs (4-byte int + 1-byte char)
        while (fread(&count, sizeof(int32_t), 1, fp) == 1 &&
               fread(&ch, sizeof(char), 1, fp) == 1)
        {
            for (int32_t j = 0; j < count; j++)
            {
                putchar(ch);
            }
        }

        fclose(fp);
    }

    return 0;
}