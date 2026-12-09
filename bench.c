#include "push_swap.h"

static void	write_text(const char *text)
{
	int	length;

	length = 0;
	while (text[length])
		length++;
	write(2, text, length);
}

static void	write_number(int number)
{
	char	buffer[12];
	int	length;

	if (number < 0)
	{
		write(2, "-", 1);
		number = -number;
	}
	length = 0;
	if (number == 0)
		buffer[length++] = '0';
	while (number > 0)
	{
		buffer[length++] = '0' + number % 10;
		number /= 10;
	}
	while (length > 0)
		write(2, &buffer[--length], 1);
}

static void	write_disorder(double value)
{
	int	thousandths;

	thousandths = (int)(value * 1000.0 + 0.5);
	write_number(thousandths / 1000);
	write(2, ".", 1);
	if (thousandths % 1000 < 100)
		write(2, "0", 1);
	if (thousandths % 1000 < 10)
		write(2, "0", 1);
	write_number(thousandths % 1000);
}

void	bench_report(t_data *data, const char *strategy,
		double disorder_value)
{
	int	operations;

	operations = data->ops.sa + data->ops.sb + data->ops.ss
		+ data->ops.pa + data->ops.pb + data->ops.ra + data->ops.rb
		+ data->ops.rr + data->ops.rra + data->ops.rrb + data->ops.rrr;
	write_text("[bench] strategy=");
	write_text(strategy);
	write_text(" disorder=");
	write_disorder(disorder_value);
	write_text(" operations=");
	write_number(operations);
	write(2, "\n", 1);
}
