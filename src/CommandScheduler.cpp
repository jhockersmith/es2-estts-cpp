#include "CommandScheduler.h"
#include <stdio.h>
#include <string.h>

void init_command_queue(CommandQueue *queue) {
    queue->count = 0;
    for(int i=0; i<MAX_COMMANDS; i++) {
        queue->commands[i].executed = false;
        queue->commands[i].command[0] = '\0';
        queue->commands[i].execute_time = 0;
    }
}

bool schedule_command(CommandQueue *queue, const char *cmd, time_t execute_time) {
    if(queue->count >= MAX_COMMANDS) return false;

    strncpy(queue->commands[queue->count].command, cmd, MAX_COMMAND_LENGTH-1);
    queue->commands[queue->count].command[MAX_COMMAND_LENGTH-1] = '\0';
    queue->commands[queue->count].execute_time = execute_time;
    queue->commands[queue->count].executed = false;

    queue->count++;
    return true;
}

void execute_due_commands(CommandQueue *queue) {
    time_t now = time(NULL);

    for(int i=0; i<queue->count; i++) {
        ScheduledCommand *cmd = &queue->commands[i];
        if(!cmd->executed && cmd->execute_time <= now) {
            printf("[EXECUTE] %s at %s", cmd->command, ctime(&cmd->execute_time));
            cmd->executed = true;
            // Here you would add actual command execution code
        }
    }
}

void print_command_queue(const CommandQueue *queue) {
    printf("Scheduled Commands (%d):\n", queue->count);
    for(int i=0; i<queue->count; i++) {
        const ScheduledCommand *cmd = &queue->commands[i];
        printf(" %02d | %s | %s | executed: %s\n", i+1, cmd->command, ctime(&cmd->execute_time), cmd->executed ? "yes" : "no");
    }
}
