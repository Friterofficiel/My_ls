#include "my_ls.h"

static void	swap_entries(t_entry *a, t_entry *b)
{
	t_entry	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

static int	compare_entries(t_entry *a, t_entry *b, t_options *opts)
{
	if (opts->opt_t)
	{
		if (a->file_stat.st_mtime < b->file_stat.st_mtime)
			return (1);
		if (a->file_stat.st_mtime > b->file_stat.st_mtime)
			return (-1);
	}
	return (my_strcmp(a->name, b->name));
}

void	sort_entries(t_entry *entries, int count, t_options *opts)
{
	int	i;
	int	j;
	int	cmp;

	if (count <= 1)
		return;
	i = 0;
	while (i < count - 1)
	{
		j = 0;
		while (j < count - i - 1)
		{
			cmp = compare_entries(&entries[j], &entries[j + 1], opts);
			if (opts->opt_r)
			{
				if (cmp < 0)
					swap_entries(&entries[j], &entries[j + 1]);
			}
			else
			{
				if (cmp > 0)
					swap_entries(&entries[j], &entries[j + 1]);
			}
			j++;
		}
		i++;
	}
}
