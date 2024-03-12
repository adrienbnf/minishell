/*
** EPITECH PROJECT, 2023
** my_putchar
** File description:
** Function that print only one character.
*/

#include <unistd.h>

int my_putchar(char c)
{
    write(1, &c, 1);
    return (1);
}
