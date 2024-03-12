/*
** EPITECH PROJECT, 2024
** Minishell1
** File description:
** Function to fo find the path of a shell comand
*/

#include "shell.h"

char *my_strcat(char *str1, char *str2)
{
    char *new = malloc(sizeof(char) * (my_strlen(str1) + my_strlen(str2) + 2));
    int index_new = 0;

    for (int i = 0; str1[i] != '\0'; ++i){
        new[index_new] = str1[i];
        index_new++;
    }
    for (int i = 0; str2[i] != '\0'; ++i){
        new[index_new] = str2[i];
        index_new++;
    }
    new[index_new] = '\0';
    return (new);
}

char **parse_path(char **env)
{
    char **path_variable = NULL;

    for (int i = 0; env[i] != NULL; ++i)
        if (env[i][0] == 'P' && env[i][1] == 'A' && env[i][2] == 'T'
            && env[i][3] == 'H')
            path_variable = my_str_to_word_array(env[i] + 5, ":");
    return path_variable;
}

char *find_path(char *command, char **env)
{
    char *path = NULL;
    char **path_array = parse_path(env);

    if (path_array == NULL)
        return NULL;
    if (command[0] == '.' && command[1] == '/'
        && access(command + 2, F_OK) != -1)
        return command;
    if (access(command, F_OK) != -1 && access(command, X_OK) != -1)
        return command;
    for (int i = 0; path_array[i] != NULL; ++i){
        path = my_strcat(path_array[i], my_strcat("/", command));
        if (access(path, F_OK) != -1 && access(path, X_OK) != -1)
            return path;
    }
    return NULL;
}
