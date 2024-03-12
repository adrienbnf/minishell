/*
** EPITECH PROJECT, 2024
** Minishell1
** File description:
** Functions that imitates terminal functions
*/

#include "shell.h"

static int env_built_in(char **env)
{
    while (*env){
        mini_printf("%s\n", *env);
        env++;
    }
    return 0;
}

static int cd_built_in(char **command, char ***env)
{
    if (error_cd(command, *env))
        return 1;
    if (my_lenarray(command) == 1)
        return go_home(env);
    if (my_lenarray(command) == 2){
        if (my_strcmp(command[1], "-") == 0)
            return go_old_pwd(env);
        if (my_strcmp(command[1], "~") == 0)
            return go_home(env);
        create_var_with_value("OLDPWD", getcwd(NULL, 0), env);
        chdir(command[1]);
        create_var_with_value("PWD", getcwd(NULL, 0), env);
    }
    return 0;
}

static void exit_built_in(int *exited, int ret)
{
    *exited = 1;
    mini_printf("exit\n");
    exit(ret);
}

static int setenv_built_in(char **command, char ***env)
{
    if (my_lenarray(command) == 1)
        env_built_in(*env);
    if (my_lenarray(command) == 2 || my_lenarray(command) == 3)
        if (error_name_var(command))
            return 1;
    if (my_lenarray(command) == 2)
        create_new_variable(command[1], env);
    if (my_lenarray(command) == 3)
        create_var_with_value(command[1], command[2], env);
    if (my_lenarray(command) > 3){
        my_puterror("setenv: Too many arguments.\n");
        return 1;
    }
    return 0;
}

static int unsetenv_built_in(char **command, char ***env)
{
    if (my_lenarray(command) == 1){
        my_puterror("unsetenv: Too few arguments.\n");
        return 1;
    }
    for (int i = 1; command[i] != NULL; ++i)
        if (my_strcmp(command[i], "*") == 0)
            return 84;
    for (int i = 1; command[i] != NULL; ++i)
        remove_variable(command[i], env);
    return 0;
}

int execute_built_in(char **command, char ***env, int *exited, int ret)
{
    if (!my_strcmp(command[0], "cd"))
        return cd_built_in(command, env);
    if (!my_strcmp(command[0], "unsetenv"))
        return unsetenv_built_in(command, env);
    if (!my_strcmp(command[0], "setenv"))
        return setenv_built_in(command, env);
    if (!my_strcmp(command[0], "exit"))
        exit_built_in(exited, ret);
    if (!my_strcmp(command[0], "env") && command[1] == NULL)
        return env_built_in(*env);
    return 84;
}
