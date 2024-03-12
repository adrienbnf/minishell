/*
** EPITECH PROJECT, 2024
** libmy
** File description:
** Function to put a string in error chanel
*/

#include <unistd.h>
#include "my.h"

int my_putcharerr(char c)
{
    write(2, &c, 1);
    return (1);
}

int my_puterror(char const *str)
{
    int i;

    i = 0;
    while (str[i] != '\0'){
        my_putcharerr(str[i]);
        i ++;
    }
    return (my_strlen(str));
}
