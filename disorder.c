#include "push_swap.h"

double disorder(t_node *stack_a)
{
    t_node *nexte;
    int mistakes = 0;
    int total_pairs = 0;
    while (stack_a)
    {
        nexte = stack_a->next;
        while (nexte)
        {
            total_pairs++;
            if (stack_a->value > nexte->value)
                mistakes++;
            nexte = nexte->next;
        }
        stack_a = stack_a->next;
    }
    
    return ((double)mistakes / (double)total_pairs);
}