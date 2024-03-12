/*
** EPITECH PROJECT, 2024
** Minishell1
** File description:
** Functions that help to the cd_built_in function
*/

#include "shell.h"

static int is_directory(char *path)
{
    struct stat buffer;
    int error = 0;

    if (my_strcmp(path, "-") == 0 || my_strcmp(path, "~") == 0)
        return 1;
    error = stat(path, &buffer);
    if (error == -1){
        my_puterror(path);
        my_puterror(": ");
        my_puterror(strerror(errno));
        my_puterror(".\n");
        return 0;
    }
    if ((buffer.st_mode & __S_IFMT) != __S_IFDIR){
        my_puterror(path);
        my_puterror(": Not a directory.\n");
        return 0;
    }
    return 1;
}

static int old_pwd_exist(char **env)
{
    for (int i = 0; env[i] != NULL; i++){
        if (env[i][0] == 'O' && env[i][1] == 'L' && env[i][2] == 'D'
            && env[i][3] == 'P' && env[i][4] == 'W' && env[i][5] == 'D'
            && env[i][6] == '=')
            return 1;
    }
    return 0;
}

int go_old_pwd(char ***env)
{
    char *temp = NULL;

    for (int i = 0; (*env)[i] != NULL; i++)
        if ((*env)[i][0] == 'O' && (*env)[i][1] == 'L' && (*env)[i][2] == 'D'
            && (*env)[i][3] == 'P' && (*env)[i][4] == 'W'
            && (*env)[i][5] == 'D' && (*env)[i][6] == '='){
            temp = (*env)[i] + 7;
            create_var_with_value("OLDPWD", getcwd(NULL, 0), env);
            chdir(temp);
            create_var_with_value("PWD", getcwd(NULL, 0), env);
        }
    return 0;
}

int go_home(char ***env)
{
    for (int i = 0; (*env)[i] != NULL; i++)
        if ((*env)[i][0] == 'H' && (*env)[i][1] == 'O' && (*env)[i][2] == 'M'
            && (*env)[i][3] == 'E' && (*env)[i][4] == '='){
            create_var_with_value("OLDPWD", getcwd(NULL, 0), env);
            chdir((*env)[i] + 5);
            create_var_with_value("PWD", getcwd(NULL, 0), env);
        }
    return 0;
}

int error_cd(char **command, char **env)
{
    if (my_lenarray(command) > 2){
        my_puterror("cd: Too many arguments.\n");
        return 1;
    }
    if (my_lenarray(command) == 2){
        if (!my_strcmp(command[1], "-") && !old_pwd_exist(env)){
            my_puterror(": No such file or directory.\n");
            return 1;
        }
        if (!is_directory(command[1]))
            return 1;
        if (my_strcmp(command[1], "-") != 0 && my_strcmp(command[1], "~") != 0
            && access(command[1], X_OK) == -1){
            my_puterror(command[1]);
            my_puterror(": Permission denied.\n");
            return 1;
        }
    }
    return 0;
}
