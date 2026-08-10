#- Makefile -#

NAME=codexion

CC=cc
CFLAGS= -g -Wall -Wextra -Werror -pthread

# Source files
ALL_FILES = $(wildcard *.c) $(wildcard */*.c)
SRC = $(ALL_FILES)

# Object files
OBJ:=$(SRC:.c=.o)  
#object bonus
OBJ_BONUS = $(BONUS_SRC:.c=.o)

#Rules

all: $(NAME)

$(NAME):$(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

clean:
	rm -f $(OBJ) $(OBJ_BONUS)

fclean:clean
	rm -f $(NAME) $(NAME_BONUS)

re:fclean all

.PHONY: all clean fclean re
