#include "push_swap.h"

static const char	*mode_name(t_sort_mode mode)
{
	if (mode == MODE_SIMPLE)
		return ("simple");
	if (mode == MODE_MEDIUM)
		return ("medium");
	if (mode == MODE_COMPLEX)
		return ("complex");
	return ("adaptive");
}

static void	run_sort(t_data *data, double disorder_value)
{
	if (data->mode == MODE_SIMPLE)
		sort_simple(data);
	else if (data->mode == MODE_MEDIUM)
		sort_medium(data);
	else if (data->mode == MODE_COMPLEX)
		sort_radix(data);
	else
		sort_adaptive(data, disorder_value);
}

int	main(int ac, char **av)
{
	t_data		data;
	int			filtered_ac;
	int			size;
	double		disorder_value;
	const char	*strategy;

	if (ac == 1)
		return (0);
	init_data(&data);
	if (parse_flags(ac, av, &data, &filtered_ac) != 0)
		return (1);
	data.stack_a = build_stack_a(av, filtered_ac);
	assign_index(data.stack_a);
	size = stack_size(data.stack_a);
	disorder_value = disorder(data.stack_a);
	strategy = mode_name(data.mode);
	if (data.mode == MODE_ADAPTIVE)
		strategy = adaptive_strategy(size, disorder_value);
	if (!is_sorted(data.stack_a))
		run_sort(&data, disorder_value);
	if (data.bench)
		bench_report(&data, strategy, disorder_value);
	free_stack(&data.stack_a);
	free_stack(&data.stack_b);
	return (0);
}
