#ifndef COMMAND_SCHEDULER_H
#define COMMAND_SCHEDULER_H

#include <stdbool.h>
#include <time.h>

#define MAX_COMMANDS 256
#define MAX_COMMAND_LENGTH 128

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    time_t execute_time; // UTC seconds since epoch
    bool executed;
} ScheduledCommand;

typedef struct {
    ScheduledCommand commands[MAX_COMMANDS];
    int count;
} CommandQueue;

// Initialize the command queue
void init_command_queue(CommandQueue *queue);

// Schedule a new command
bool schedule_command(CommandQueue *queue, const char *cmd, time_t execute_time);

// Execute commands that are due
void execute_due_commands(CommandQueue *queue);

// Print all scheduled commands (for debugging/logging)
void print_command_queue(const CommandQueue *queue);

#endif // COMMAND_SCHEDULER_H
