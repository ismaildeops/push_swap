#include "push_swap.h"

static int	str_equal(const char *left, const char *right)
{
	int	i;

	i = 0;
	while (left[i] && right[i] && left[i] == right[i])
		i++;
	return (left[i] == right[i]);
}

static int	set_mode(t_data *data, t_sort_mode mode, int *mode_seen)
{
	if (*mode_seen && data->mode != mode)
		return (1);
	data->mode = mode;
	*mode_seen = 1;
	return (0);
}

int	parse_flags(int ac, char **av, t_data *data, int *filtered_ac)
{
	int	i;
	int	count;
	int	mode_seen;
	int	error;

	i = 1;
	count = 1;
	mode_seen = 0;
	error = 0;
	while (i < ac && !error)
	{
		if (str_equal(av[i], "--bench"))
			data->bench = 1;
		else if (str_equal(av[i], "--simple"))
			error = set_mode(data, MODE_SIMPLE, &mode_seen);
		else if (str_equal(av[i], "--medium"))
			error = set_mode(data, MODE_MEDIUM, &mode_seen);
		else if (str_equal(av[i], "--complex"))
			error = set_mode(data, MODE_COMPLEX, &mode_seen);
		else if (str_equal(av[i], "--adaptive"))
			error = set_mode(data, MODE_ADAPTIVE, &mode_seen);
		else
			av[count++] = av[i];
		i++;
	}
	if (count == 1)
		error = 1;
	if (error)
	{
		write(2, "Error\n", 6);
		return (1);
	}
	av[count] = NULL;
	*filtered_ac = count;
	return (0);
}
