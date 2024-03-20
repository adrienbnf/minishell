##
## EPITECH PROJECT, 2023
## Setting_up
## File description:
## Makefile to compile libmy
##

SRC	=	mini_printf.c	\
		my_putchar.c	\
		my_putstr.c	\
		my_strlen.c	\
		my_put_nbr.c	\
		my_str_to_word_array.c\
		my_strcmp.c\
		my_lenarray.c\
		my_strdup.c\
		my_puterror.c\
		my_strconcat.c\

OBJ	=	$(SRC:.c=.o)

NAME	=	libmy.a

HEADER  =	my.h

all:	$(NAME)

$(NAME):	$(OBJ)
	ar rc $(NAME) $(OBJ)
	cp $(NAME) ../

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)
	rm -f ../$(NAME)

re:	fclean all
