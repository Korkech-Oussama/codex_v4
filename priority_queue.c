# include "parsing/parser.h"


int	is_priority_coders(t_coder *coder1, t_coder *coder2)
{
	long long deadline1;
	long long deadline2;

	if (strcmp(coder1->args->scheduler, "fifo") == 0)
	{
		if (coder1->arrivale_time == coder2->arrivale_time)
			return (coder1->id < coder2->id);
		else
			return (coder1->arrivale_time < coder2->arrivale_time);
	}
	else
	{
		deadline1 = coder1->last_compile_time +	coder1->args->time_to_burnout;
		deadline2 = coder2->last_compile_time + coder2->args->time_to_burnout;
		if (deadline1 == deadline2)
			return (coder1->id < coder2->id);
		else
			return (deadline1 < deadline2);
	}
}


void	swap_coders(t_queue *queue, int index_a, int index_b)
{
	t_coder *temp_coder;

	temp_coder = queue->waiters[index_a];
	queue->waiters[index_a] = queue->waiters[index_b];
	queue->waiters[index_b] = temp_coder;
}

void	heap_push(t_queue *queue, t_coder *new_coder)
{
	int curr_index;

	curr_index = queue->nb_waiters;
	queue->waiters[curr_index] = new_coder;
	queue->nb_waiters++;
	while (curr_index > 0)
	{
		if (is_priority_coders(queue->waiters[curr_index], queue->waiters[(curr_index - 1) / 2]))
		{
			swap_coders(queue, curr_index, (curr_index - 1) / 2);
			curr_index = (curr_index - 1) / 2;
		}
		else
			break ;
	}
}


void	heapify(t_queue *queue, int index)
{
	int	smallest_index;
	int	left_child_i;
	int	right_child_i;

	smallest_index = index;
	left_child_i = (smallest_index * 2) + 1;
	right_child_i = (smallest_index * 2) + 2;

	if (left_child_i < queue->nb_waiters)
		if (is_priority_coders(queue->waiters[left_child_i], queue->waiters[smallest_index]))
			smallest_index = left_child_i;
	if (right_child_i < queue->nb_waiters)
		if (is_priority_coders(queue->waiters[right_child_i], queue->waiters[smallest_index]))
			smallest_index = right_child_i;
	if (smallest_index != index)
	{
		swap_coders(queue, index, smallest_index);
		heapify(queue, smallest_index);
	}
}


t_coder	*heap_pop(t_queue *queue)
{
	t_coder *poped_coder;

	if (queue->nb_waiters == 0)
		return (NULL);
	poped_coder = queue->waiters[0];
	queue->waiters[0] = queue->waiters[queue->nb_waiters - 1];
	queue->nb_waiters--;
	heapify(queue, 0);
	return (poped_coder);
}
