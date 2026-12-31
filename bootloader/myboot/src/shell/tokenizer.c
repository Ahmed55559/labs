#include "shell.h"

int tokenizer(char *cmd, char *argv[], int max_args)
{
    int argc = 0;
    char *p = cmd;

    while (*p != '\0')
    {
        /* 1. Skip consecutive spaces */
        while (*p == ' ')
        {
            p++;
        }

        /* 2. Stop if we reached the end */
        if (*p == '\0')
        {
            break;
        }

        /* 3. Check capacity before storing a pointer */
        if (argc >= max_args)
        {
            return -1;
        }

        /* 4. Save the beginning of the token */
        argv[argc] = p;

        /* 5. Advance until space or end of string */
        while (*p != ' ' && *p != '\0')
        {
            p++;
        }

        /* 6. Terminate the token */
        if (*p == ' ')
        {
            *p = '\0';
            p++;
        }

        /* 7. Count the token */
        argc++;
    }

    return argc;
}
