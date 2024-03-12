/*
** EPITECH PROJECT, 2024
** minishell1
** File description:
** Function that turn a char* into a char**
*/

#include "my.h"

int is_separator(char c, char *separators)
{
    while (*separators){
        if (*separators == c)
            return 1;
        separators++;
    }
    return 0;
}

static int len_line(char *str, char *separators)
{
    int count = 0;

    for (int i = 0; !is_separator(str[i], separators) && str[i] != '\0'; ++i)
        count ++;
    return count;
}

int num_args(char *str, char *separators)
{
    int count = 0;
    int i = 0;

    while (str[i] != '\0'){
        for (; is_separator(str[i], separators) && str[i] != '\0'; ++i);
        if (str[i] != '\0')
            count++;
        for (; !is_separator(str[i], separators) && str[i] != '\0'; ++i);
    }
    return count;
}

void alloc_lines(char *str, char **array, char *separators)
{
    int index_line = 0;
    int i = 0;
    int size = 0;

    while (str[i] != '\0'){
        for (; is_separator(str[i], separators) && str[i] != '\0'; ++i);
        if (str[i] != '\0'){
            size = len_line(str + i, separators);
            array[index_line] = malloc(sizeof(char) * (size + 1));
            size = 0;
            index_line++;
        }
        for (; !is_separator(str[i], separators) && str[i] != '\0'; ++i);
    }
    array[index_line] = NULL;
}

void fill_lines(char *str, char **array, char *separators)
{
    int line = 0;
    int col = 0;
    int i = 0;
    int size = 0;

    while (str[i] != '\0'){
        for (; is_separator(str[i], separators) && str[i] != '\0'; ++i);
        for (; !is_separator(str[i], separators) && str[i] != '\0'; ++i){
            array[line][col] = str[i];
            col++;
        }
        if (str[i] != '\0'){
            array[line][col] = '\0';
            col = 0;
            line++;
        }
    }
}

char **my_str_to_word_array(char *str, char *separators)
{
    char **array = NULL;

    if (str == NULL || my_strlen(str) == 0)
        return NULL;
    array = malloc(sizeof(char *) * (num_args(str, separators) + 1));
    alloc_lines(str, array, separators);
    fill_lines(str, array, separators);
    return array;
}
