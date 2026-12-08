
#include "push_swap.h"
#include <limits.h>
#include <stdlib.h>
#include <unistd.h>

static void	free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

static void	fail_parse(t_node **a, char **split)
{
	free_split(split);
	free_stack(a);
	write(2, "Error\n", 6);
	exit(1);
}

static int	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

static int	get_sign(char *token, int *i)
{
	int	sign;

	sign = 1;
	if (token[*i] == '-' || token[*i] == '+')
	{
		if (token[*i] == '-')
			sign = -1;
		(*i)++;
	}
	return (sign);
}

static int	add_digit(long *num, int digit, long limit)
{
	if (*num > limit / 10)
		return (0);
	if (*num == limit / 10 && digit > limit % 10)
		return (0);
	*num = *num * 10 + digit;
	return (1);
}

static int	is_valid_token(char *token)
{
	int		i;
	int		sign;
	int		digit;
	long	num;
	long	limit;

	i = 0;
	num = 0;
	sign = get_sign(token, &i);
	if (!token[i])
		return (0);
	limit = INT_MAX;
	if (sign == -1)
		limit = (long)INT_MAX + 1;
	while (token[i])
	{
		if (!is_digit(token[i]))
			return (0);
		digit = token[i] - '0';
		if (!add_digit(&num, digit, limit))
			return (0);
		i++;
	}
	return (1);
}

static int	is_duplicate(t_node *a, int num)
{
	while (a)
	{
		if (a->value == num)
			return (1);
		a = a->next;
	}
	return (0);
}

static void	process_split(t_node **a, char **split)
{
	int		j;
	int		num;
	t_node	*node;

	j = 0;
	while (split[j])
	{
		if (!is_valid_token(split[j]))
			fail_parse(a, split);
		num = ft_atoi(split[j]);
		if (is_duplicate(*a, num))
			fail_parse(a, split);
		node = new_node(num);
		if (!node)
			fail_parse(a, split);
		add_back(a, node);
		j++;
	}
	free_split(split);
}

t_node	*build_stack_a(char **av, int ac)
{
	t_node	*a;
	char	**split;
	int		i;

	a = NULL;
	i = 1;
	while (i < ac)
	{
		if (!av[i] || !av[i][0])
			fail_parse(&a, NULL);
		split = ft_split(av[i], ' ');
		if (!split || !split[0])
			fail_parse(&a, split);
		process_split(&a, split);
		i++;
	}
	return (a);
}
