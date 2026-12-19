#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    // keep run state outside the file loop so runs merge across file boundaries
    int prev = EOF;
    int32_t count = 0;

    for (int i = 1; i < argc; i++)
    {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL)
        {
            printf("my-zip: cannot open file\n");
            exit(1);
        }

        int curr;
        while ((curr = fgetc(fp)) != EOF)
        {
            if (prev == EOF)
            {
                prev = curr;
                count = 1;
            }
            else if (curr == prev)
            {
                count++;
            }
            else
            {
                // 4-byte binary count + 1-byte char
                char out_ch = (char)prev;
                fwrite(&count, sizeof(int32_t), 1, stdout);
                fwrite(&out_ch, sizeof(char), 1, stdout);
                prev = curr;
                count = 1;
            }
        }

        fclose(fp);
    }

    // flush last run
    if (count > 0)
    {
        char out_ch = (char)prev;
        fwrite(&count, sizeof(int32_t), 1, stdout);
        fwrite(&out_ch, sizeof(char), 1, stdout);
    }

    return 0;
}