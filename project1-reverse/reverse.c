#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

typedef struct Node
{
    char *line;
    struct Node *next;
} Node;

int main(int argc, char *argv[])
{
    if (argc > 3)
    {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    FILE *in = stdin;
    FILE *out = stdout;

    // check if in/out point to the same file via inode before truncating output
    if (argc == 3)
    {
        struct stat st_in, st_out;
        if (stat(argv[1], &st_in) == 0 && stat(argv[2], &st_out) == 0)
        {
            if (st_in.st_dev == st_out.st_dev && st_in.st_ino == st_out.st_ino)
            {
                fprintf(stderr, "Input and output file must differ\n");
                exit(1);
            }
        }
    }

    if (argc >= 2)
    {
        in = fopen(argv[1], "r");
        if (in == NULL)
        {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }

    if (argc == 3)
    {
        out = fopen(argv[2], "w");
        if (out == NULL)
        {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            fclose(in);
            exit(1);
        }
    }

    // push each line to the front of the list so traversal prints in reverse
    Node *head = NULL;
    char *line = NULL;
    size_t cap = 0;

    while (getline(&line, &cap, in) != -1)
    {
        Node *new_node = malloc(sizeof(Node));
        if (new_node == NULL)
        {
            fprintf(stderr, "malloc failed\n");
            free(line);
            exit(1);
        }
        new_node->line = line;
        new_node->next = head;
        head = new_node;

        // reset so getline allocates a fresh buffer for the next line
        line = NULL;
        cap = 0;
    }
    free(line);

    Node *curr = head;
    while (curr != NULL)
    {
        fprintf(out, "%s", curr->line);
        Node *temp = curr;
        curr = curr->next;
        free(temp->line);
        free(temp);
    }

    if (in != stdin)
        fclose(in);
    if (out != stdout)
        fclose(out);

    return 0;
}