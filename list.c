#include "my_ls.h"

static int list_recursive(const char *path, t_options *opts);

int	list_directory(const char *path, t_options *opts, int print_header)
{
	t_entry	*entries;
	int	count;

	if (print_header)
	{
		my_putstr(path);
		my_putstr(":\n");
	}
	entries = read_entries(path, opts, &count);
	if (!entries && errno != 0)
		return (1);
	sort_entries(entries, count, opts);
	if (opts->opt_l)
		display_long(entries, count, opts);
	else
		display_simple(entries, count);
	if (opts->opt_R)
	{
		list_recursive(path, opts);
	}
	free_entries(entries, count);
	return (0);
}

static int	list_recursive(const char *path, t_options *opts)
{
	t_entry	*entries;
	int	count;
	int	i;

	entries = read_entries(path, opts, &count);
	if (!entries)
		return (0);
	sort_entries(entries, count, opts);
	i = 0;
	while (i < count)
	{
		if (S_ISDIR(entries[i].file_stat.st_mode))
		{
			if (my_strcmp(entries[i].name, ".") != 0 && 
			    my_strcmp(entries[i].name, "..") != 0)
			{
				my_putchar('\n');
				list_directory(entries[i].full_path, opts, 1);
			}
		}
		i++;
	}
	free_entries(entries, count);
	return (0);
}

static void	handle_single_arg(const char *name, t_options *opts)
{
	t_entry	entry;
	
	entry.name = (char *)name;
	entry.full_path = (char *)name;
	if (get_file_stat(name, &entry.file_stat, opts) != 0)
	{
		my_putstr("my_ls: cannot access '");
		my_putstr(name);
		my_putstr("': ");
		my_putstr(strerror(errno));
		my_putchar('\n');
		return;
	}
	if (opts->opt_l)
		display_long(&entry, 1, opts);
	else
	{
		my_putstr(name);
		my_putchar('\n');
	}
}

int	process_args(int argc, char **argv, t_options *opts)
{
	int	i;
	int	n_args;
	int	ret;

	ret = 0;
	n_args = argc - optind;
	if (n_args == 0)
	{
		return (list_directory(".", opts, 0));
	}
	i = optind;
	while (i < argc)
	{
		struct stat st;
		if (get_file_stat(argv[i], &st, opts) == 0)
		{
			if (opts->opt_d || !S_ISDIR(st.st_mode))
			{
				handle_single_arg(argv[i], opts);
			}
			else
			{
				if (list_directory(argv[i], opts, (n_args > 1)) != 0)
					ret = 1;
			}
			if (i < argc - 1 && !opts->opt_d && S_ISDIR(st.st_mode))
				my_putchar('\n');
		}
		i++;
	}
	return (ret);
}
