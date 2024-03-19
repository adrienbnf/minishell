/*
** EPITECH PROJECT, 2024
** Minishell2
** File description:
** Functions related to specials mangement
*/

#include "shell.h"

int is_special(char c)
{
    if (c == '>' || c == '<' || c == ';' || c == '|')
        return 1;
    return 0;
}
