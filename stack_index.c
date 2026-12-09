#include "push_swap.h"

void stack_index(t_node *stack)
{
    t_node *head = stack;
    t_node *curent;
    int     count;
    while (stack)
    {
        count = 0;
        curent = head;  
        while (curent)
        {
            if (stack->value > curent->value)
                count++;
            curent = curent->next;
        }
        stack->index = count;
        stack = stack->next;
    }
}