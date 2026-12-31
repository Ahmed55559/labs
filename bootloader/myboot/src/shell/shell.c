#include "shell.h"

#include <stdint.h>
#define SHELL_MAX_ARGS 10U


int string_compare(const char *str1, const char *str2)
{
    uint16_t i = 0;

    while (str1[i] == str2[i])
    {
        if (str1[i] == '\0')
            return 1;

        i++;
    }

    return 0;
}

int shell_execute(int argc, char *argv[])
{
    const struct shell_command *commands;
    int command_count = get_commands(&commands);

    for (int i = 0; i < command_count; i++)
    {
        if (string_compare(commands[i].name, argv[0]))
        {
            return commands[i].handler(argc, argv);
        }
    }

    uart_puts("Invalid command: ");
    uart_puts(argv[0]);
    uart_puts("\r\n");

    return 1;
}

void shell(void)
{
    char input_buffer[100];
    uint16_t input_len;

    uart_puts("================================\n");
    uart_puts("       MyBoot Bootloader\n");
    uart_puts("================================\n");
    uart_puts("UART initialized successfully.\n\n");

    while (1)
    {
        uart_puts("myboot> ");

        input_len = uart_getl(input_buffer, sizeof(input_buffer));

        if (input_len == 0U)
        {
            continue;
        }

        char *argv[SHELL_MAX_ARGS];
        int argc = tokenizer(input_buffer, argv, SHELL_MAX_ARGS);

        if (argc < 0)
        {
            uart_puts("Error: too many arguments.\r\n");
            continue;
        }

        if (argc == 0)
        {
            continue;
        }

        shell_execute(argc, argv);

    }
}