/*
** EPITECH PROJECT, 2023
** my.h
** File description:
** Header file that contains all the prototypes of the functions in libmy.a
*/

#ifndef MY_H_
    #define MY_H_
    #define UNUSED(x) (void)(x)
    #include <stddef.h>
    #include <unistd.h>
    #include <sys/wait.h>
    #include <string.h>
    #include <errno.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <fcntl.h>
    #include <sys/types.h>
    #include <dirent.h>
    #include <sys/stat.h>

int mini_printf(const char *, ...);
int my_putchar(char);
int my_put_nbr(int);
int my_putstr(char const *);
int my_strlen(char const *);
int my_puterror(char const *str);
char *my_strdup(char const *);
char *my_strcat(char *, char *);
int my_strcmp(char const *, char const *);
int my_lenarray(char **);
char *my_strconcat(char *, char *);
int loop_shell(char ***, int);
int loop_shell_tty(char ***, int);
int execute_built_in(char **, char ***, int);
int error_cd(char **, char **);
int my_input(char **, char *);
char *find_path(char *, char **);
char **my_str_to_word_array(char *, char *);
int create_new_variable(char *, char ***);
int create_var_with_value(char *, char *, char ***);
int go_home(char ***);
int remove_variable(char *, char ***);
int go_old_pwd(char ***);
char *delete_line_return(char *);
int error_name_var(char **);
int is_special(char);
char *delim_specials(char *);
int handle_command(char **, char ***, int);
char **get_specials(char *);
int manage_redirection(char **, char **, char ***, int);
char **part_of_array(char **, int, int);
int loop_redir(char **, char **, char ***, int);

#endif /* MY_H_ */
