#include "shell.h"

#include <stdint.h>

int exec_cmd_help(int argc, char *argv[])
{
    uart_puts("Available commands:\r\n");
    uart_puts("  help     - Show available commands\r\n");
    uart_puts("  version  - Show bootloader version\r\n");
    uart_puts("  info     - Show platform information\r\n");
    uart_puts("  clear    - Clear terminal\r\n");
    return 0;
}
int exec_cmd_version(int argc, char *argv[])
{
    uart_puts("MyBoot version 0.1\r\n");
    return 0;
}
int exec_cmd_info(int argc, char *argv[])
{
    uart_puts("Platform: ARM Cortex-A9\r\n");
    uart_puts("Board: VExpress-A9\r\n");
    uart_puts("UART: PL011\r\n");
    return 0;
}
int exec_cmd_clear(int argc, char *argv[])
{
    uart_puts("Clear command received.\r\n");
    return 0;
}

const struct shell_command commands[] =
    {
        {"help", exec_cmd_help},
        {"version", exec_cmd_version},
        {"info", exec_cmd_info},
        {"clear", exec_cmd_clear},
};

int get_commands(const struct shell_command **cmds)
{
    *cmds = commands;

    return sizeof(commands) / sizeof(commands[0]);
}