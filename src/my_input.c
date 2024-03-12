/*
** EPITECH PROJECT, 2024
** Minishell1
** File description:
** Function that is a cheap scanf
*/

#include "shell.h"

int my_input(char **buffer, char *print)
{
    int size = 0;
    size_t buffer_size = 0;

    my_putstr(print);
    size = getline(buffer, &buffer_size, stdin);
    return size;
}
