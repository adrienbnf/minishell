/*
** EPITECH PROJECT, 2024
** Minishell2
** File description:
** Functions that manage redirections in command line
*/

#include "shell.h"

static int choose_exit_status(int status1, int status2)
{
    if (WEXITSTATUS(status2) != 0)
        return WEXITSTATUS(status2);
    if (WEXITSTATUS(status1) != 0)
        return WEXITSTATUS(status1);
    return 0;
}

static int read_command(char **line, char **redir, char ***env, int *stock)
{
    int pid_child = fork();
    int fd[2] = {stock[1], stock[2]};
    int ret = 0;

    if (pid_child == 0){
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        close(fd[1]);
        ret = manage_redirection(line, redir, env, stock[0]);
        exit(ret);
    }
    return pid_child;
}

static int write_command(char **line, char **redir, char ***env, int *stock)
{
    int pid_child = fork();
    int fd[2] = {stock[1], stock[2]};
    int ret = 0;

    if (pid_child == 0){
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);
        ret = manage_redirection(line, redir, env, stock[0]);
        exit(ret);
    }
    return pid_child;
}

static int db_right_redir_func(char **line, char ***env, int *data)
{
    int fd_ptr = 0;
    char **path = my_str_to_word_array(line[data[1] + 1], " \t");
    int stock_stdout = dup(STDOUT_FILENO);
    int status = 0;
    char **line_part = part_of_array(line, data[1], data[1]);
    char *redir[] = {NULL};

    fd_ptr = open(path[0], O_CREAT | O_APPEND | O_WRONLY, S_IRGRP | S_IROTH
    | S_IRUSR | S_IWUSR);
    dup2(fd_ptr, STDOUT_FILENO);
    status = manage_redirection(line_part, redir, env, data[0]);
    close(fd_ptr);
    dup2(stock_stdout, STDOUT_FILENO);
    return status;
}

static int right_redir_func(char **line, char ***env, int *data)
{
    int fd_ptr = 0;
    char **path = my_str_to_word_array(line[data[1] + 1], " \t");
    int stock_stdout = dup(STDOUT_FILENO);
    int status = 0;
    char **line_part = part_of_array(line, data[1], data[1]);
    char *redir[] = {NULL};

    fd_ptr = open(path[0], O_CREAT | O_TRUNC | O_WRONLY, S_IRGRP | S_IROTH
    | S_IRUSR | S_IWUSR);
    dup2(fd_ptr, STDOUT_FILENO);
    status = manage_redirection(line_part, redir, env, data[0]);
    close(fd_ptr);
    dup2(stock_stdout, STDOUT_FILENO);
    return status;
}

static int pipe_func(char **line, char **redir, char ***env, int *data)
{
    int pid1 = 0;
    int fd[2];
    int pid2 = 0;
    int status[2] = {0, 0};
    char **line_part = part_of_array(line, 0, data[1]);
    char **redir_part = part_of_array(redir, 0, data[1] - 1);
    int stock[3] = {data[0], 0, 0};

    pipe(fd);
    stock[1] = fd[0];
    stock[2] = fd[1];
    pid1 = write_command(line_part, redir_part, env, stock);
    line_part = part_of_array(line, data[1] + 1, my_lenarray(line) - 1);
    redir_part = part_of_array(redir, data[1] + 1, my_lenarray(redir) - 1);
    pid2 = read_command(line_part, redir_part, env, stock);
    close(fd[0]);
    close(fd[1]);
    waitpid(pid1, &status[0], 0);
    waitpid(pid2, &status[1], 0);
    return choose_exit_status(status[0], status[1]);
}

int loop_redir(char **line, char **redirections, char ***env, int ret)
{
    int ret_val = 0;
    int data[2] = {ret, 0};

    for (int i = 0; redirections[i] != NULL; ++i){
        data[1] = i;
        if (!my_strcmp(redirections[i], "|"))
            return pipe_func(line, redirections, env, data);
        if (!my_strcmp(redirections[i], ">"))
            return right_redir_func(line, env, data);
        if (!my_strcmp(redirections[i], ">>"))
            return db_right_redir_func(line, env, data);
    }
    return ret_val;
}

int manage_redirection(char **line, char **redirections, char ***env, int ret)
{
    int ret_val = 0;

    if (my_lenarray(redirections) == 0)
        return handle_command(my_str_to_word_array(line[0], " \t"), env, ret);
    ret_val = loop_redir(line, redirections, env, ret);
    return ret_val;
}
