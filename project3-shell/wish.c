#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_ARGS 128
#define MAX_PIDS 128

char **search_paths = NULL;
int path_count = 0;

void print_error(const char *msg)
{
    write(STDERR_FILENO, msg, strlen(msg));
}

void free_paths(void)
{
    for (int i = 0; i < path_count; i++)
    {
        free(search_paths[i]);
    }
    free(search_paths);
    search_paths = NULL;
    path_count = 0;
}

void set_paths(char **new_paths, int count)
{
    free_paths();
    if (count == 0)
    {
        return; // empty path disables external commands
    }
    search_paths = malloc(sizeof(char *) * count);
    if (search_paths == NULL)
    {
        print_error("Error: memory allocation failed\n");
        exit(1);
    }
    for (int i = 0; i < count; i++)
    {
        search_paths[i] = strdup(new_paths[i]);
    }
    path_count = count;
}

int tokenize(char *str, char *args[], int max_args)
{
    int count = 0;
    char *saveptr = NULL;
    char *tok = strtok_r(str, " \t\r\n", &saveptr);
    while (tok != NULL && count < max_args - 1)
    {
        args[count++] = tok;
        tok = strtok_r(NULL, " \t\r\n", &saveptr);
    }
    args[count] = NULL;
    return count;
}

char *find_executable(const char *cmd)
{
    for (int i = 0; i < path_count; i++)
    {
        size_t len = strlen(search_paths[i]) + strlen(cmd) + 2;
        char *full_path = malloc(len);
        if (full_path == NULL)
        {
            return NULL;
        }
        snprintf(full_path, len, "%s/%s", search_paths[i], cmd);
        if (access(full_path, X_OK) == 0)
        {
            return full_path;
        }
        free(full_path);
    }
    return NULL;
}

// runs a single command segment; returns child PID if forked, otherwise -1
pid_t execute_command(char *segment)
{
    char *outfile = NULL;

    // check for output redirection
    char *redir = strchr(segment, '>');
    if (redir != NULL)
    {
        *redir = '\0';
        char *right = redir + 1;

        if (strchr(right, '>') != NULL)
        {
            print_error("Error: multiple redirection operators\n");
            return -1;
        }

        char *out_tokens[MAX_ARGS];
        int out_count = tokenize(right, out_tokens, MAX_ARGS);
        if (out_count != 1)
        {
            print_error("Error: redirection requires exactly one output file\n");
            return -1;
        }
        outfile = out_tokens[0];
    }

    char *args[MAX_ARGS];
    int argc = tokenize(segment, args, MAX_ARGS);
    if (argc == 0)
    {
        if (outfile != NULL)
        {
            print_error("Error: missing command before redirection\n");
        }
        return -1;
    }

    // built-ins: exit, cd, path
    if (strcmp(args[0], "exit") == 0)
    {
        if (argc > 1)
        {
            print_error("Error: exit does not take arguments\n");
            return -1;
        }
        free_paths();
        exit(0);
    }

    if (strcmp(args[0], "cd") == 0)
    {
        if (argc != 2)
        {
            print_error("Error: cd requires exactly one argument\n");
            return -1;
        }
        if (chdir(args[1]) != 0)
        {
            print_error("Error: cd failed (directory not found)\n");
        }
        return -1;
    }

    if (strcmp(args[0], "path") == 0)
    {
        set_paths(&args[1], argc - 1);
        return -1;
    }

    char *exec_path = find_executable(args[0]);
    if (exec_path == NULL)
    {
        print_error("Error: command not found in path\n");
        return -1;
    }

    pid_t pid = fork();
    if (pid < 0)
    {
        print_error("Error: fork failed\n");
        free(exec_path);
        return -1;
    }
    else if (pid == 0)
    {
        // redirect both stdout and stderr to outfile per spec
        if (outfile != NULL)
        {
            int fd = open(outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0)
            {
                print_error("Error: cannot open redirection output file\n");
                _exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            dup2(fd, STDERR_FILENO);
            close(fd);
        }

        execv(exec_path, args);
        print_error("Error: execv failed\n");
        _exit(1);
    }

    free(exec_path);
    return pid;
}

int main(int argc, char *argv[])
{
    FILE *input = stdin;
    int interactive = 1;

    if (argc > 2)
    {
        print_error("Error: too many arguments (usage: ./wish [batch_file])\n");
        exit(1);
    }
    else if (argc == 2)
    {
        input = fopen(argv[1], "r");
        if (input == NULL)
        {
            print_error("Error: cannot open batch file\n");
            exit(1);
        }
        interactive = 0;
    }

    char *default_path[] = {"/bin"};
    set_paths(default_path, 1);

    char *line = NULL;
    size_t cap = 0;

    while (1)
    {
        if (interactive)
        {
            printf("wish> ");
            fflush(stdout);
        }

        if (getline(&line, &cap, input) == -1)
        {
            break;
        }

        // split parallel commands on '&' and launch all before waiting
        pid_t pids[MAX_PIDS];
        int pid_count = 0;
        char *saveptr = NULL;
        char *segment = strtok_r(line, "&", &saveptr);

        while (segment != NULL)
        {
            pid_t pid = execute_command(segment);
            if (pid > 0 && pid_count < MAX_PIDS)
            {
                pids[pid_count++] = pid;
            }
            segment = strtok_r(NULL, "&", &saveptr);
        }

        for (int i = 0; i < pid_count; i++)
        {
            waitpid(pids[i], NULL, 0);
        }
    }

    free(line);
    free_paths();
    if (!interactive)
    {
        fclose(input);
    }
    return 0;
}