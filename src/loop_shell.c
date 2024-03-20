/*
** EPITECH PROJECT, 2024
** Minishell1
** File description:
** Function that is the center of the program
*/

#include "shell.h"

int loop_shell(char ***env, int ret)
{
    char *buffer = NULL;
    int size = my_input(&buffer, "");
    char **line = NULL;
    char **commands = NULL;
    char **redirections = NULL;
    int ret_val = 0;

    if (size == -1)
        exit(ret);
    if (my_strlen(delete_line_return(buffer)) == 0)
        return 0;
    buffer = delete_line_return(delim_specials(buffer));
    commands = my_str_to_word_array(buffer, ";");
    for (int i = 0; commands[i] != NULL; ++i){
        redirections = get_specials(commands[i]);
        line = my_str_to_word_array(commands[i], "|><");
        ret_val = manage_redirection(line, redirections, env, ret);
    }
    return ret_val;
}

int loop_shell_tty(char ***env, int ret)
{
    char *buffer = NULL;
    int size = my_input(&buffer, "$> ");
    char **line = NULL;
    char **commands = NULL;
    char **redirections = NULL;
    int ret_val = 0;

    if (size == -1)
        exit(ret);
    if (my_strlen(delete_line_return(buffer)) == 0)
        return 0;
    buffer = delete_line_return(delim_specials(buffer));
    commands = my_str_to_word_array(buffer, ";");
    for (int i = 0; commands[i] != NULL; ++i){
        redirections = get_specials(commands[i]);
        line = my_str_to_word_array(commands[i], "|><");
        ret_val = manage_redirection(line, redirections, env, ret);
    }
    return ret_val;
}
