#include <stdlib.h>

char	*read_file(char *pathname);
char	**parse_dict(char *dict, int *size);
int		print_number(char **tab, int size, char *nb);
void	free_dict(char **tab, int size);
void	ft_putstr(char *str);
int		is_number(char *s);

int	run(char *path, char *nb)
{
	char	*dict;
	char	**tab;
	int		size;
	int		ret;

	dict = read_file(path);
	if (dict == NULL)
	{
		ft_putstr("Dict Error\n");
		return (1);
	}
	tab = parse_dict(dict, &size);
	free(dict);
	if (tab == NULL)
		return (1);
	ret = print_number(tab, size, nb);
	if (ret == 0)
		ft_putstr("Dict Error\n");
	free_dict(tab, size);
	return (!ret);
}

int	main(int argc, char **argv)
{
	if (argc != 2 && argc != 3)
	{
		ft_putstr("Error\n");
		return (1);
	}
	if (!is_number(argv[argc - 1]))
	{
		ft_putstr("Error\n");
		return (1);
	}
	if (argc == 3)
		return (run(argv[1], argv[2]));
	return (run("numbers.dict", argv[1]));
}
