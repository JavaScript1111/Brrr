/* SPDX-License-Identifier: MIT */
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_ARGS 64

/* Split words in place, supporting quotes and backslash escapes. */
static int split(char *line, char **args)
{
    char *readp = line, *writep = line;
    int count = 0;

    while (*readp) {
        int quote = 0;
        while (*readp == ' ' || *readp == '\t' || *readp == '\n')
            readp++;
        if (!*readp)
            break;
        if (count == MAX_ARGS - 1) {
            fprintf(stderr, "brsh: too many arguments\n");
            return -1;
        }
        args[count++] = writep;
        while (*readp) {
            char c = *readp++;
            if (!quote && (c == ' ' || c == '\t' || c == '\n'))
                break;
            if (c == '\\' && quote != '\'') {
                if (!*readp || *readp == '\n') {
                    fprintf(stderr, "brsh: incomplete escape\n");
                    return -1;
                }
                *writep++ = *readp++;
            } else if (c == '\'' || c == '"') {
                if (!quote)
                    quote = c;
                else if (quote == c)
                    quote = 0;
                else
                    *writep++ = c;
            } else if (!quote && strchr("|&;<>$`", c)) {
                fprintf(stderr, "brsh: pipes, redirection and expansions are not supported\n");
                return -1;
            } else {
                *writep++ = c;
            }
        }
        if (quote) {
            fprintf(stderr, "brsh: unclosed quote\n");
            return -1;
        }
        *writep++ = '\0';
    }
    args[count] = NULL;
    return count;
}

int main(void)
{
    char *line = NULL;
    size_t size = 0;
    int interactive = isatty(STDIN_FILENO);

    if (!getenv("PATH"))
        setenv("PATH", "/bin:/sbin:/usr/bin:/usr/sbin", 1);
    signal(SIGINT, SIG_IGN);
    if (interactive)
        puts("Brrr shell. Type help for commands.");
    for (;;) {
        char *args[MAX_ARGS];
        int count, status;
        pid_t pid;

        if (interactive) {
            fputs("brrr> ", stdout);
            fflush(stdout);
        }
        if (getline(&line, &size, stdin) < 0)
            break;
        count = split(line, args);
        if (count <= 0)
            continue;
        if (!strcmp(args[0], "exit"))
            break;
        if (!strcmp(args[0], "help")) {
            puts("Built-ins: help, cd [directory], exit");
            puts("Other commands: ls, cat, ping, aplay, amixer and more.");
            puts("Quotes work; pipes, redirection and expansions are not supported.");
            continue;
        }
        if (!strcmp(args[0], "cd")) {
            const char *dir = count > 1 ? args[1] : getenv("HOME");
            if (count > 2)
                fprintf(stderr, "cd: too many arguments\n");
            else if (chdir(dir && *dir ? dir : "/") < 0)
                perror("cd");
            continue;
        }
        fflush(stdout);
        pid = fork();
        if (pid < 0) {
            perror("fork");
            continue;
        }
        if (pid == 0) {
            signal(SIGINT, SIG_DFL);
            execvp(args[0], args);
            perror(args[0]);
            _exit(127);
        }
        while (waitpid(pid, &status, 0) < 0 && errno == EINTR)
            ;
    }
    free(line);
    return 0;
}
