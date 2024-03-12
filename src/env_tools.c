/*
** EPITECH PROJECT, 2024
** Minishell1
** File description:
** Function that are useful for the setenv built_in
*/

#include "shell.h"

static int my_is_alphanum(char c)
{
    if ((c <= 'Z' && c >= 'A') || (c <= 'z' && c >= 'a')
        || (c <= '9' && c >= '0') || c == '_')
        return 1;
    return 0;
}

static int my_is_alpha(char c)
{
    if ((c <= 'Z' && c >= 'A') || (c <= 'z' && c >= 'a')
        || c == '_')
        return 1;
    return 0;
}

int error_name_var(char **command)
{
    if (!my_is_alpha(command[1][0])){
        my_puterror("setenv: Variable name must begin with a letter.\n");
        return 1;
    }
    for (int i = 0; command[1][i] != '\0'; ++i)
        if (!my_is_alphanum(command[1][i])){
            my_puterror("setenv: Variable name must ");
            my_puterror("contain alphanumeric characters.\n");
            return 1;
        }
    return 0;
}

static char *name_var(char *str)
{
    int count = 0;
    char *name = NULL;

    for (int i = 0; str[i] != '='; ++i)
        count++;
    name = malloc(sizeof(char) * (count + 1));
    for (int i = 0; str[i] != '='; ++i)
        name[i] = str[i];
    name[count] = '\0';
    return name;
}

static int not_in_env(char *name, char **env)
{
    for (int i = 0; env[i] != NULL; i++)
        if (my_strcmp(name_var(env[i]), name) == 0)
            return 0;
    return 1;
}

static int replace_var(char *name, char ***env, char *content)
{
    for (int i = 0; (*env)[i] != NULL; i++)
        if (my_strcmp(name_var((*env)[i]), name) == 0){
            (*env)[i] = content;
            return 0;
        }
    return 0;
}

char **add_line(char **env)
{
    char **array = malloc(sizeof(char *) * (my_lenarray(env) + 2));

    for (int i = 0; env[i] != NULL; i++)
        array[i] = my_strdup(env[i]);
    array[my_lenarray(env)] = NULL;
    array[my_lenarray(env) + 1] = NULL;
    return array;
}

int remove_variable(char *name, char ***env)
{
    char **array = NULL;
    int j = 0;

    if (not_in_env(name, *env))
        return 0;
    array = malloc(sizeof(char *) * my_lenarray(*env));
    for (int i = 0; (*env)[i] != NULL; i++)
        if (my_strcmp(name_var((*env)[i]), name) != 0){
            array[j] = my_strdup((*env)[i]);
            j++;
        }
    array[my_lenarray(*env) - 1] = NULL;
    *env = array;
    return 0;
}

int create_new_variable(char *name, char ***env)
{
    char **new_env = NULL;

    if (!not_in_env(name, *env)){
        replace_var(name, env, my_strcat(name, "="));
        return 0;
    }
    new_env = add_line(*env);
    new_env[my_lenarray(new_env)] = my_strcat(name, "=");
    *env = new_env;
    return 0;
}

int create_var_with_value(char *name_var, char *name_val, char ***env)
{
    char **new_env = NULL;
    char *var = my_strcat(name_var, "=");

    if (!not_in_env(name_var, *env)){
        replace_var(name_var, env, my_strcat(var, name_val));
        return 0;
    }
    new_env = add_line(*env);
    new_env[my_lenarray(new_env)] = my_strcat(var, name_val);
    *env = new_env;
    return 0;
}
