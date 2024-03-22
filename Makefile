##
## EPITECH PROJECT, 2023
## makefile
## File description:
## Makefile
##

SRC	:=	src/main.c			\
		src/loop_shell.c 	\
		src/find_path.c  	\
		src/built_in.c	 	\
		src/cd_tools.c 	 	\
		src/env_tools.c	 	\
		src/my_input.c 		\
		src/handle_command.c 	\
		src/delim_specials.c 	\
		src/part_of_array.c \
		src/specials_management.c	\
		src/manage_redirections.c 	\
		src/delete_line_return.c	\

OBJ	:=	${SRC:.c=.o}

NAME	:=	mysh

CFLAGS	:= 	-Wall -Wextra -g3

LDFLAGS	:=	-Llib -lmy

CPPFLAGS	:=	-Iinclude

all: ${NAME}

fclean: clean
	make fclean -C lib/my
	rm -f ${NAME}

clean:
	make clean -C lib/my
	rm -f ${OBJ}

re: fclean
	${MAKE} all

${NAME}: ${OBJ}
	make -C lib/my
	${CC} ${OBJ} ${LDFLAGS} -o ${NAME}

.PHONY: all re fclean clean
