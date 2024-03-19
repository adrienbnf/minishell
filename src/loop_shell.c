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
    char **command = NULL;

    if (size == -1)
        exit(ret);
    if (my_strlen(delete_line_return(buffer)) == 0)
        return 0;
    buffer = delete_line_return(delim_specials(buffer));
    line = my_str_to_word_array(buffer, "|><;");
    if (my_lenarray(line) == 1)
        return handle_command(my_str_to_word_array(buffer, " \t"), env, ret);
    return 0;
}

int loop_shell_tty(char ***env, int ret)
{
    char *buffer = NULL;
    int size = my_input(&buffer, "$> ");
    char **line = NULL;
    char **command = NULL;

    if (size == -1)
        exit(ret);
    if (my_strlen(delete_line_return(buffer)) == 0)
        return 0;
    buffer = delete_line_return(delim_specials(buffer));
    line = my_str_to_word_array(buffer, "|><;");
    if (my_lenarray(line) == 1)
        return handle_command(my_str_to_word_array(buffer, " \t"), env, ret);
    return 0;
}
