/*
** EPITECH PROJECT, 2024
** Minishell2
** File description:
** Functions related to specials mangement
*/

#include "shell.h"

int is_special(char c)
{
    if (c == '>' || c == '<' || c == '|')
        return 1;
    return 0;
}

static int nb_specials(char *buffer)
{
    int count = 0;

    for (int i = 0; buffer[i] != '\0'; ++i){
        if (is_special(buffer[i]) && !is_special(buffer[i + 1]))
            count++;
        if (is_special(buffer[i]) && is_special(buffer[i + 1])
            && (buffer[i] == '<' || buffer[i] == '>')
            && buffer[i] == buffer[i + 1]){
                count++;
                i++;
            }
    }
    return count;
}

static void fill_array_specials(char **specials, char *buffer)
{
    int j = 0;

    for (int i = 0; buffer[i] != '\0'; ++i){
        if (is_special(buffer[i]) && !is_special(buffer[i + 1])){
            specials[j] = malloc(sizeof(char) * 2);
            specials[j][0] = buffer[i];
            specials[j][1] = '\0';
            j++;
        }
        if (is_special(buffer[i]) && is_special(buffer[i + 1])
            && (buffer[i] == '<' || buffer[i] == '>')
            && buffer[i] == buffer[i + 1]){
                specials[j] = malloc(sizeof(char) * 3);
                specials[j][0] = buffer[i];
                specials[j][1] = buffer[i + 1];
                specials[j][2] = '\0';
                i++;
                j++;
            }
    }
}

int error_specials(char *buffer)
{
    return 0;
}

char **get_specials(char *buffer)
{
    char **specials = malloc(sizeof(char *) * (nb_specials(buffer) + 1));

    fill_array_specials(specials, buffer);
    specials[nb_specials(buffer)] = NULL;
    return specials;
}
