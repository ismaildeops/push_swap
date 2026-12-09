NAME		= push_swap
CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRCS		= main.c \
			  flags.c \
			  parse.c \
			  stack_utils.c \
			  ops_swap_push.c \
			  ops_swap_push_two.c \
			  ops_rotate.c \
			  ops_rotate_two.c \
			  sort_small.c \
			  sort_simple.c \
			  sort_medium.c \
			  sort_lis.c \
			  sort_radix.c \
			  adaptive.c \
			  bench.c \
			  ft_atoi.c \
			  ft_split.c \
			  stack_index.c \
			  disorder.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
