NAME		= push_swap
CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRCS		= main.c \
			  parse.c \
			  stack_utils.c \
			  ops_swap_push.c \
			  ops_swap_push_two.c \
			  ops_rotate.c \
			  ops_rotate_two.c \
			  sort_small.c \
			  sort_radix.c \
			  ft_atoi.c \
			  ft_split.c \
			  stack_index.c \
			  disorder.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC)  $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC)  -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re