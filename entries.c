#include "my_ls.h"

int	get_file_stat(const char *path, struct stat *buf, t_options *opts)
{
	if (opts->opt_L)
		return (stat(path, buf));
	return (lstat(path, buf));
}

static int	fill_entry(t_entry *entry, const char *path, const char *name, t_options *opts)
{
	entry->name = my_strdup(name);
	entry->full_path = path_join(path, name);
	if (!entry->name || !entry->full_path)
		return (1);
	if (get_file_stat(entry->full_path, &entry->file_stat, opts) != 0)
	{
		my_putstr("my_ls: cannot access '");
		my_putstr(entry->full_path);
		my_putstr("': ");
		my_putstr(strerror(errno));
		my_putchar('\n');
		return (1);
	}
	return (0);
}

static int	should_skip(const char *name, t_options *opts)
{
	if (name[0] != '.')
		return (0);
	if (opts->opt_a)
		return (0);
	if (opts->opt_A)
	{
		if (my_strcmp(name, ".") == 0 || my_strcmp(name, "..") == 0)
			return (1);
		return (0);
	}
	return (1);
}

t_entry	*read_entries(const char *path, t_options *opts, int *count)
{
	DIR		*dir;
	struct dirent	*read_dir;
	t_entry		*entries;
	int		i;

	*count = 0;
	dir = opendir(path);
	if (!dir)
	{
		my_putstr("my_ls: cannot open directory '");
		my_putstr(path);
		my_putstr("': ");
		my_putstr(strerror(errno));
		my_putchar('\n');
		return (NULL);
	}
	while ((read_dir = readdir(dir)) != NULL)
	{
		if (!should_skip(read_dir->d_name, opts))
			(*count)++;
	}
	closedir(dir);
	entries = malloc(sizeof(t_entry) * (*count));
	if (!entries)
		return (NULL);
	dir = opendir(path);
	i = 0;
	while ((read_dir = readdir(dir)) != NULL && i < *count)
	{
		if (!should_skip(read_dir->d_name, opts))
		{
			if (fill_entry(&entries[i], path, read_dir->d_name, opts) == 0)
				i++;
		}
	}
	closedir(dir);
	return (entries);
}

void	free_entries(t_entry *entries, int count)
{
	int	i;

	if (!entries)
		return;
	i = 0;
	while (i < count)
	{
		free(entries[i].name);
		free(entries[i].full_path);
		i++;
	}
	free(entries);
}
