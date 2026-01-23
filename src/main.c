/*
** EPITECH PROJECT, 2024
** Stumper
** File description:
** Main function of the program
*/

#include "shell.h"

int len_array(char **array)
{
    int len = 0;

    while (*array){
        len++;
        array++;
    }
    return len;
}

int main(int ac, char **av, char **env)
{
    UNUSED(av);
    int ret = 0;
    int exited = 0;

    if (ac != 1)
        return 84;
    if (isatty(0))
        while (!exited)
            ret = loop_shell_tty(&env, ret);
    else {
        while (1){
            ret = loop_shell(&env, ret);
        }
    }
    return ret;
}
