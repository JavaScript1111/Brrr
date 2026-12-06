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

#ifndef BRSH_CURL
#define BRSH_CURL "/usr/bin/curl"
#endif

/* One user-facing command: get an HTTP(S) URL and print its response. */
static void get_url(const char *url)
{
    pid_t child;
    int status;

    fflush(stdout);
    child = fork();
    if (child < 0) {
        perror("fork");
        return;
    }
    if (child == 0) {
        signal(SIGINT, SIG_DFL);
        execl(BRSH_CURL, "curl", "--disable", "--fail", "--silent",
              "--show-error", "--location", "--max-time", "60",
              "--proto", "=http,https", "--proto-redir", "=http,https",
              "--", url, (char *)NULL);
        perror("curl");
        _exit(127);
    }
    while (waitpid(child, &status, 0) < 0) {
        if (errno != EINTR) {
            perror("waitpid");
            return;
        }
    }
    if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
        fprintf(stderr, "get: download failed (curl exit %d)\n", WEXITSTATUS(status));
    else if (WIFSIGNALED(status))
        fprintf(stderr, "get: interrupted\n");
}

int main(void)
{
    char *line = NULL;
    size_t size = 0;
    int interactive = isatty(STDIN_FILENO);

    signal(SIGINT, SIG_IGN);
    if (interactive)
        puts("Brrr internet terminal. Use: get https://example.com (Ctrl+D to log out)");
    for (;;) {
        char *save, *command, *url, *extra;
        if (interactive) {
            fputs("brrr> ", stdout);
            fflush(stdout);
        }
        if (getline(&line, &size, stdin) < 0)
            break;
        command = strtok_r(line, " \t\r\n", &save);
        if (!command)
            continue;
        url = strtok_r(NULL, " \t\r\n", &save);
        extra = strtok_r(NULL, " \t\r\n", &save);
        if (strcmp(command, "get") || !url || extra ||
            (strncmp(url, "https://", 8) && strncmp(url, "http://", 7))) {
            fprintf(stderr, "Usage: get https://example.com\n");
            continue;
        }
        get_url(url);
    }
    free(line);
    return 0;
}
