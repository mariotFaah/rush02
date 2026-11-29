Mba soloy an'ito le makefile svp

NAME = rush-02

SRCS = ./main.c ./decomp_number.c ./display.c ./set_tab_file.c ./utils.c ./calcul_number.c

OBJS = ${SRCS:.c=.o}

CC = cc
CFLAGS = -Wall -Wextra -Werror

all: ${NAME}

${NAME}: ${OBJS}
    ${CC} ${CFLAGS} -o ${NAME} ${OBJS}

%.o: %.c
    ${CC} ${CFLAGS} -c $< -o $@

clean:
    rm -f ${OBJS}

fclean: clean
    rm -f ${NAME}

re: fclean all

.PHONY: all clean fclean re
