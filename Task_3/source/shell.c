#include "shell.h"
#include "frame_buffer.h"
#include "input.h"
#include "type.h"
#include "io.h"

/* 
   Command function prototypes
    */
void cmd_help(char *args);
void cmd_clear(char *args);
void cmd_echo(char *args);
void cmd_version(char *args);
void cmd_shutdown(char *args);

/* 
   Command table
    */
struct command {
    const char* name;
    void (*function)(char* args);
};

struct command commands[] = {
    {"help",    cmd_help},
    {"clear",   cmd_clear},
    {"echo",    cmd_echo},
    {"version", cmd_version},
    {"shutdown", cmd_shutdown},
};

int command_count = sizeof(commands) / sizeof(commands[0]);


int strcmp(const char* a, const char* b)
{
    while (*a && (*a == *b)) {
        a++;
        b++;
    }
    return *(unsigned char*)a - *(unsigned char*)b;
}

/* Split input into command + args */
void parse_command(char *input, char **cmd, char **args)
{
    /* Skip leading spaces */
    while (*input == ' ') input++;

    *cmd = input;

    /* Find space between command and arguments */
    while (*input && *input != ' ') input++;

    if (*input == '\0') {
        *args = 0;
        return;
    }

    /* Null-terminate command */
    *input++ = '\0';

    /* Skip extra spaces */
    while (*input == ' ') input++;

    *args = (*input) ? input : 0;
}

/* 
       Command handlers
    */
void cmd_help(char *args)
{
    (void)args;   // prevent unused parameter warning

    fb_write_string("Available commands:\n", 0xF, 0x1);
    fb_write_string("  help      - Show this help\n", 0xF, 0x1);
    fb_write_string("  clear     - Clear the screen\n", 0xF, 0x1);
    fb_write_string("  echo [t]  - Print text\n", 0xF, 0x1);
    fb_write_string("  version   - Show OS version\n", 0xF, 0x1);
    fb_write_string("  shutdown  - Halt CPU\n", 0xF, 0x1);
}

void cmd_clear(char *args)
{
    (void)args;

    fb_clear(0x1);
}

void cmd_version(char *args)
{
    (void)args;

    fb_write_string("TinyOS v0.1 (Worksheet 2)\n", 0xF, 0x1);
}

void cmd_shutdown(char *args)
{
    (void)args;

    fb_write_string("System halted.\n", 0xF, 0x1);
    while (1) {
        __asm__ __volatile__("hlt");
    }
}

void cmd_echo(char *args)
{
    if (args)
        fb_write_string(args, 0xF, 0x1);
    fb_write_char('\n', 0xF, 0x1);
}


/* 
       Main shell loop
    */
void shell_start()
{
    char buffer[128];

    while (1)
    {
        fb_write_string("myos> ", 0xF, 0x1);

        /* Read user input */
        readline(buffer, sizeof(buffer));

        char *cmd = 0;
        char *args = 0;

        parse_command(buffer, &cmd, &args);

        if (*cmd == 0)
            continue;   // empty input

        int found = 0;

        for (int i = 0; i < command_count; i++)
        {
            if (!strcmp(cmd, commands[i].name)) {
                commands[i].function(args);
                found = 1;
                break;
            }
        }

        if (!found) {
            fb_write_string("Unknown command: ", 0xC, 0x1);
            fb_write_string(cmd, 0xC, 0x1);
            fb_write_char('\n', 0xC, 0x1);
        }
    }
}
