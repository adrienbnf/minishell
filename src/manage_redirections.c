/*
** EPITECH PROJECT, 2024
** Minishell2
** File description:
** Functions that manage redirections in command line
*/

#include "shell.h"

int manage_redirection(char **line, char **specials, char ***env, int ret)
{
    int ret_val = 0;

    if (my_lenarray(specials) == 0)
        return handle_command(my_str_to_word_array(line[0], " \t"), env, ret);
    return ret_val;
}
