/*
** EPITECH PROJECT, 2024
** Minishell1
** File description:
** Function that is the center of the program
*/

#include "shell.h"

static int is_personnal_built_in(char *name)
{
    if (!my_strcmp(name, "cd") || !my_strcmp(name, "unsetenv")
        || !my_strcmp(name, "setenv") || !my_strcmp(name, "exit")
        || !my_strcmp(name, "env"))
        return 1;
    return 0;
}

static int error_return(char **command)
{
    my_puterror(command[0]);
    my_puterror(": Command not found.\n");
    return 1;
}

static int signaled_return(int status)
{
    char *signal_message = strsignal(WTERMSIG(status));

    my_puterror(signal_message);
    my_puterror("\n");
    return status;
}

int child_process(char *built_in, char **command, char **env)
{
    execve(built_in, command, env);
    if (errno == ENOEXEC){
        my_puterror(built_in);
        my_puterror(": Exec format error. Wrong Architecture.\n");
        exit(1);
    }
    if (errno == EACCES){
        my_puterror(built_in);
        my_puterror(": Permission denied.\n");
        exit(1);
    }
    exit(1);
}

int parent_process(int pid_child)
{
    int status = 0;

    waitpid(pid_child, &status, 0);
    if (WIFSIGNALED(status))
        return signaled_return(status);
    return WEXITSTATUS(status);
}

int loop_shell(char ***env, int *exited, int ret)
{
    char *buffer = NULL;
    int size = my_input(&buffer, "");
    char **command = NULL;
    char *built_in = NULL;
    int pid_child = 0;

    if (size == -1)
        exit(ret);
    if (my_strlen(delete_line_return(buffer)) == 0)
        return 0;
    command = my_str_to_word_array(delete_line_return(buffer), " \t");
    if (is_personnal_built_in(command[0]))
        return execute_built_in(command, env, exited, ret);
    built_in = find_path(command[0], *env);
    if (built_in == NULL)
        return error_return(command);
    pid_child = fork();
    if (pid_child == 0)
        child_process(built_in, command, *env);
    return parent_process(pid_child);
}

int loop_shell_tty(char ***env, int *exited, int ret)
{
    char *buffer = NULL;
    int size = my_input(&buffer, "$> ");
    char **command = NULL;
    char *built_in = NULL;
    int pid_child = 0;

    if (size == -1)
        exit(ret);
    if (my_strlen(delete_line_return(buffer)) == 0)
        return 0;
    command = my_str_to_word_array(delete_line_return(buffer), " \t");
    if (is_personnal_built_in(command[0]))
        return execute_built_in(command, env, exited, ret);
    built_in = find_path(command[0], *env);
    if (built_in == NULL)
        return error_return(command);
    pid_child = fork();
    if (pid_child == 0)
        child_process(built_in, command, *env);
    return parent_process(pid_child);
}
