/*
** EPITECH PROJECT, 2024
** Minishell2
** File description:
** Function that get a part of an array and return it
*/

#include "shell.h"

char **part_of_array(char **array, int begin, int end)
{
    char **new = malloc(sizeof(char *) * (end - begin + 2));
    int k = 0;

    for (int i = begin; i <= end; ++i){
        new[k] = array[i];
        k++;
    }
    new[end - begin + 1] = NULL;
    return new;
}
