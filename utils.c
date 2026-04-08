#include "my_ls.h"

void	my_putchar(char c)
{
	write(1, &c, 1);
}

void	my_putstr(const char *str)
{
	int	i;

	if (!str)
		return;
	i = 0;
	while (str[i] != '\0')
	{
		my_putchar(str[i]);
		i++;
	}
}

int	my_strlen(const char *str)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i] != '\0')
		i++;
	return (i);
}

void	my_putnbr(long n)
{
	if (n < 0)
	{
		my_putchar('-');
		n = -n;
	}
	if (n >= 10)
	{
		my_putnbr(n / 10);
	}
	my_putchar((char)(n % 10 + '0'));
}

int	my_strcmp(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	while (s1[i] != '\0' && s2[i] != '\0' && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

char	*my_strdup(const char *src)
{
	char	*dest;
	int	i;
	int	len;

	len = my_strlen(src);
	dest = malloc(sizeof(char) * (len + 1));
	if (!dest)
		return (NULL);
	i = 0;
	while (i < len)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

char	*path_join(const char *dir, const char *name)
{
	int	len_dir;
	int	len_name;
	char	*path;
	int	i;
	int	j;

	len_dir = my_strlen(dir);
	len_name = my_strlen(name);
	path = malloc(sizeof(char) * (len_dir + len_name + 2));
	if (!path)
		return (NULL);
	i = 0;
	while (i < len_dir)
	{
		path[i] = dir[i];
		i++;
	}
	if (len_dir > 0 && path[len_dir - 1] != '/')
		path[i++] = '/';
	j = 0;
	while (j < len_name)
	{
		path[i++] = name[j++];
	}
	path[i] = '\0';
	return (path);
}

int	count_digits(long n)
{
	int	count;

	count = 1;
	if (n < 0)
	{
		count++;
		n = -n;
	}
	while (n >= 10)
	{
		n /= 10;
		count++;
	}
	return (count);
}

void	print_padded_number(long n, int width)
{
	int	digits;

	digits = count_digits(n);
	while (digits < width)
	{
		my_putchar(' ');
		digits++;
	}
	my_putnbr(n);
}

void	print_padded_str(const char *str, int width)
{
	int	len;

	len = my_strlen(str);
	my_putstr(str);
	while (len < width)
	{
		my_putchar(' ');
		len++;
	}
}
