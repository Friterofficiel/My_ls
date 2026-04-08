#include "my_ls.h"

static int	parse_options(int argc, char **argv, t_options *opts)
{
	int	c;

	c = getopt(argc, argv, "lRrdtaAL");
	while (c != -1)
	{
		if (c == 'l')
			opts->opt_l = 1;
		else if (c == 'R')
			opts->opt_R = 1;
		else if (c == 'r')
			opts->opt_r = 1;
		else if (c == 'd')
			opts->opt_d = 1;
		else if (c == 't')
			opts->opt_t = 1;
		else if (c == 'a')
			opts->opt_a = 1;
		else if (c == 'A')
			opts->opt_A = 1;
		else if (c == 'L')
			opts->opt_L = 1;
		else
		{
			my_putstr("my_ls: invalid option -- '");
			my_putchar((char)optopt);
			my_putstr("'\n");
			return (1);
		}
		c = getopt(argc, argv, "lRrdtaAL");
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_options	opts;
	int		ret;

	opts.opt_l = 0;
	opts.opt_R = 0;
	opts.opt_r = 0;
	opts.opt_d = 0;
	opts.opt_t = 0;
	opts.opt_a = 0;
	opts.opt_A = 0;
	opts.opt_L = 0;
	if (parse_options(argc, argv, &opts) != 0)
		return (2);
	ret = process_args(argc, argv, &opts);
	return (ret);
}
