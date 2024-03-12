/*
** EPITECH PROJECT, 2024
** Minishell1
** File description:
** Function that delete the \n at the end of a str
*/

#include "shell.h"

char *delete_line_return(char *str)
{
    char *str_copy = NULL;

    if (str[my_strlen(str) - 1] == '\n'){
        str_copy = malloc(sizeof(char) * my_strlen(str));
        for (int i = 0; i < my_strlen(str) - 1; ++i)
            str_copy[i] = str[i];
        str_copy[my_strlen(str) - 1] = '\0';
        return str_copy;
    }
    return str;
}
