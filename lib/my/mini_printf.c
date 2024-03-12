/*
** EPITECH PROJECT, 2023
** mini printf
** File description:
** Function that can print int, char and str.
*/

#include <stdarg.h>
#include "my.h"

int print_flags(char flag, va_list args)
{
    int ret = 0;

    switch (flag){
        case 'd':
            ret = my_put_nbr(va_arg(args, int));
            return ret;
        case 'i':
            ret = my_put_nbr(va_arg(args, int));
            return ret;
        case 's':
            ret = my_putstr(va_arg(args, char *));
            return ret;
        case 'c':
            ret = my_putchar(va_arg(args, int));
            return ret;
        case '%':
            ret = my_putchar('%');
            return ret;
    }
    return (-20000001);
}

int verrif_flag(char flag)
{
    switch (flag){
        case 'd':
            return 0;
        case 'i':
            return 0;
        case 's':
            return 0;
        case 'c':
            return 0;
        case '%':
            return 0;
        default:
            return 1;
    }
}

int verrif_error(const char *format)
{
    int is_error = 0;

    for (int i = 0; format[i] != '\0'; ++i){
        if (format[i] == '%'){
            i ++;
            is_error = verrif_flag(format[i]);
        }
        if (is_error == 1)
            return is_error;
    }
    return is_error;
}

int mini_printf(const char *format, ...)
{
    int numb_char = 0;
    va_list args;

    va_start(args, format);
    if (verrif_error(format) == 1)
        return -1;
    for (int i = 0; format[i] != '\0'; ++i){
        if (format[i] == '%'){
            i ++;
            numb_char += print_flags(format[i], args);
        } else {
            my_putchar(format[i]);
            numb_char ++;
        }
    }
    va_end(args);
    return (numb_char);
}
