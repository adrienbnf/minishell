/*
** EPITECH PROJECT, 2024
** Minihell1
** File description:
** Function that return the lenght of an array
*/

#include "my.h"

int my_lenarray(char **array)
{
    int len = 0;

    while (array[len] != NULL)
        len ++;
    return len;
}
