#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
} t_node;

typedef struct s_ops_count
{
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
} t_ops_count;

typedef enum e_sort_mode
{
	MODE_ADAPTIVE,
	MODE_SIMPLE,
	MODE_MEDIUM,
	MODE_COMPLEX
} t_sort_mode;

typedef struct s_data
{
	t_node		*stack_a;
	t_node		*stack_b;
	t_ops_count	ops;
	t_sort_mode	mode;
	int			bench;
} t_data;

/* Parsing and flags */
t_node		*build_stack_a(char **av, int ac);
int			parse_flags(int ac, char **av, t_data *data, int *filtered_ac);

/* Stack utilities */
t_node		*new_node(int value);
void		add_back(t_node **stack, t_node *node);
void		free_stack(t_node **stack);
int			stack_size(t_node *stack);
int			is_sorted(t_node *stack);
void		assign_index(t_node *stack);
void		stack_index(t_node *stack);
void		init_data(t_data *data);

/* Operations */
void		sa(t_data *data);
void		sb(t_data *data);
void		ss(t_data *data);
void		pa(t_data *data);
void		pb(t_data *data);
void		ra(t_data *data);
void		rb(t_data *data);
void		rr(t_data *data);
void		rra(t_data *data);
void		rrb(t_data *data);
void		rrr(t_data *data);

/* Sorting */
void		sort_small(t_data *data);
void		sort_simple(t_data *data);
void		sort_medium(t_data *data);
void		sort_lis(t_data *data);
void		sort_radix(t_data *data);
void		sort_adaptive(t_data *data, double disorder_value);
const char	*adaptive_strategy(int size, double disorder_value);

/* Utilities and reporting */
int			ft_atoi(char *str);
char		**ft_split(char const *s, char c);
double		disorder(t_node *stack_a);
void		bench_report(t_data *data, const char *strategy,
				double disorder_value);

#endif
