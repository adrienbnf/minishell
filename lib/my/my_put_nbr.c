/*
** EPITECH PROJECT, 2023
** my_put_nbr
** File description:
** Function that prints an int in the terminal.
*/

#include "my.h"

int my_put_nbr(int nb)
{
    int a;
    int len = 1;

    if (nb < 0){
        my_putchar('-');
        nb = nb * (-1);
        len ++;
    }
    a = nb % 10;
    if (nb > 9){
        len += my_put_nbr(nb / 10);
        my_putchar(a + 48);
    } else {
        my_putchar(nb + 48);
    }
    return (len);
}
