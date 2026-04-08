#ifndef MY_LS_H
# define MY_LS_H

# include <unistd.h>
# include <stdlib.h>
# include <dirent.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <pwd.h>
# include <grp.h>
# include <time.h>
# include <errno.h>
# include <string.h>

typedef struct s_options
{
	int	opt_l;
	int	opt_R;
	int	opt_r;
	int	opt_d;
	int	opt_t;
	int	opt_a;
	int	opt_A;
	int	opt_L;
}	t_options;

typedef struct s_entry
{
	char		*name;
	char		*full_path;
	struct stat	file_stat;
}	t_entry;

void	my_putchar(char c);
void	my_putstr(const char *str);
void	my_putnbr(long n);
int	my_strlen(const char *str);
int	my_strcmp(const char *s1, const char *s2);
char	*my_strdup(const char *src);
char	*path_join(const char *dir, const char *name);
void	print_padded_number(long n, int width);
void	print_padded_str(const char *str, int width);
int	count_digits(long n);

t_entry	*read_entries(const char *path, t_options *opts, int *count);
void	free_entries(t_entry *entries, int count);
int	get_file_stat(const char *path, struct stat *buf, t_options *opts);

void	sort_entries(t_entry *entries, int count, t_options *opts);

void	display_simple(t_entry *entries, int count);
void	display_long(t_entry *entries, int count, t_options *opts);

int	process_args(int argc, char **argv, t_options *opts);
int	list_directory(const char *path, t_options *opts, int print_header);

#endif
