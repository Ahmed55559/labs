#ifndef SHELL_H
#define SHELL_H

#include "pl011.h"

struct shell_command
{
    const char *name;
    int (*handler)(int argc, char *argv[]);
};

int tokenizer(char *cmd, char *argv[], int max_args);

void shell(void);

int get_commands(const struct shell_command **cmds);

extern const struct shell_command commands[];

#endif