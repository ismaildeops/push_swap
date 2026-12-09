#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
}	t_node;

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
}	t_ops_count;

typedef struct s_data
{
	t_node		*stack_a;
	t_node		*stack_b;
	t_ops_count	ops;
	int			bench;
}	t_data;

/* parse.c */
t_node	*build_stack_a(char **av, int ac);

/* stack_utils.c */
t_node	*new_node(int value);
void	add_back(t_node **stack, t_node *node);
void	free_stack(t_node **stack);
int		stack_size(t_node *stack);
int		is_sorted(t_node *stack);
void	assign_index(t_node *stack);
void	init_data(t_data *data);

/* ops swap push */
void	sa(t_data *data);
void	sb(t_data *data);
void	ss(t_data *data);
void	pa(t_data *data);
void	pb(t_data *data);

/* ops rotate */
void	ra(t_data *data);
void	rb(t_data *data);
void	rr(t_data *data);
void	rra(t_data *data);
void	rrb(t_data *data);
void	rrr(t_data *data);

/* Libft */
int		ft_atoi(char *str);
char	**ft_split(char const *s, char c);



void stack_index(t_node *stack);
double disorder(t_node *stack_a);

#endif