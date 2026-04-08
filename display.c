#include "my_ls.h"

static void	print_permissions(struct stat *st)
{
	if (S_ISDIR(st->st_mode)) my_putchar('d');
	else if (S_ISLNK(st->st_mode)) my_putchar('l');
	else if (S_ISCHR(st->st_mode)) my_putchar('c');
	else if (S_ISBLK(st->st_mode)) my_putchar('b');
	else if (S_ISFIFO(st->st_mode)) my_putchar('p');
	else if (S_ISSOCK(st->st_mode)) my_putchar('s');
	else my_putchar('-');

	my_putchar((st->st_mode & S_IRUSR) ? 'r' : '-');
	my_putchar((st->st_mode & S_IWUSR) ? 'w' : '-');
	my_putchar((st->st_mode & S_IXUSR) ? 'x' : '-');
	my_putchar((st->st_mode & S_IRGRP) ? 'r' : '-');
	my_putchar((st->st_mode & S_IWGRP) ? 'w' : '-');
	my_putchar((st->st_mode & S_IXGRP) ? 'x' : '-');
	my_putchar((st->st_mode & S_IROTH) ? 'r' : '-');
	my_putchar((st->st_mode & S_IWOTH) ? 'w' : '-');
	my_putchar((st->st_mode & S_IXOTH) ? 'x' : '-');
}

static void	print_time(struct stat *st)
{
	struct tm	*tm_info;
	char		buf[13];

	tm_info = localtime(&st->st_mtime);
	strftime(buf, sizeof(buf), "%b %e %R", tm_info);
	my_putstr(buf);
}

static void	print_link_target(t_entry *entry)
{
	char	buf[1024];
	ssize_t	len;

	if (S_ISLNK(entry->file_stat.st_mode))
	{
		len = readlink(entry->full_path, buf, sizeof(buf) - 1);
		if (len != -1)
		{
			buf[len] = '\0';
			my_putstr(" -> ");
			my_putstr(buf);
		}
	}
}

static int	get_max_digits(t_entry *entries, int count)
{
	long	max_size;
	int	i;

	max_size = 0;
	i = 0;
	while (i < count)
	{
		if (entries[i].file_stat.st_size > max_size)
			max_size = entries[i].file_stat.st_size;
		i++;
	}
	return (count_digits(max_size));
}

static void	display_single_long(t_entry *entry, int size_width)
{
	struct passwd	*pwd;
	struct group	*grp;

	print_permissions(&entry->file_stat);
	my_putstr("  ");
	print_padded_number((long)entry->file_stat.st_nlink, 2);
	my_putchar(' ');
	pwd = getpwuid(entry->file_stat.st_uid);
	if (pwd) print_padded_str(pwd->pw_name, 8);
	else my_putnbr((long)entry->file_stat.st_uid);
	my_putstr("  ");
	grp = getgrgid(entry->file_stat.st_gid);
	if (grp) print_padded_str(grp->gr_name, 8);
	else my_putnbr((long)entry->file_stat.st_gid);
	my_putchar(' ');
	print_padded_number((long)entry->file_stat.st_size, size_width);
	my_putchar(' ');
	print_time(&entry->file_stat);
	my_putchar(' ');
	my_putstr(entry->name);
	print_link_target(entry);
	my_putchar('\n');
}

void	display_simple(t_entry *entries, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		my_putstr(entries[i].name);
		my_putchar('\n');
		i++;
	}
}

void	display_long(t_entry *entries, int count, t_options *opts)
{
	int	i;
	long	total_blocks;
	int	size_width;

	(void)opts;
	if (count == 0)
		return;
	total_blocks = 0;
	i = 0;
	while (i < count)
	{
		total_blocks += entries[i].file_stat.st_blocks;
		i++;
	}
	my_putstr("total ");
	my_putnbr(total_blocks / 2);
	my_putchar('\n');
	size_width = get_max_digits(entries, count);
	i = 0;
	while (i < count)
	{
		display_single_long(&entries[i], size_width);
		i++;
	}
}
