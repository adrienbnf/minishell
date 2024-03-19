/*
** EPITECH PROJECT, 2024
** Minishell2
** File description:
** Functions that put spaces after and before a special character
*/

#include "shell.h"

static int get_new_size(char *str)
{
    int count = 0;

    for (int i = 0; str[i] != '\0'; ++i){
        if (is_special(str[i]) && str[i + 1] != str[i])
            count += 2;
        if (is_special(str[i]) && str[i + 1] == str[i]){
            count += 3;
            i++;
        }
        count++;
    }
    return count;
}

static void fill_new_str(char *buffer, char *new, int j)
{
    for (int i = 0; buffer[i] != '\0'; ++i){
        if (!is_special(buffer[i]))
            new[j] = buffer[i];
        if (is_special(buffer[i]) && buffer[i + 1] != buffer[i]){
            new[j] = ' ';
            new[j + 1] = buffer[i];
            new[j + 2] = ' ';
            j += 2;
        }
        if (is_special(buffer[i]) && buffer[i + 1] == buffer[i]){
            new[j] = ' ';
            new[j + 1] = buffer[i];
            new[j + 2] = buffer[i + 1];
            new[j + 3] = ' ';
            j += 3;
            i++;
        }
        j++;
    }
}

char *delim_specials(char *buffer)
{
    char *new = malloc(sizeof(char) * (get_new_size(buffer) + 1));
    int j = 0;

    fill_new_str(buffer, new, j);
    new[get_new_size(buffer)] = '\0';
    return new;
}
