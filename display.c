char	*find_value(char **tab, int size, char *key);
int		print_groups(char **tab, int size, char *nb, int *started);
void	ft_putstr(char *str);
void	ft_putchar(char c);

int	print_key(char **tab, int size, char *key, int *started)
{
	char	*w;

	w = find_value(tab, size, key);
	if (w == 0)
		return (0);
	if (*started)
		ft_putchar(' ');
	ft_putstr(w);
	*started = 1;
	return (1);
}

int	print_number(char **tab, int size, char *nb)
{
	int	started;
	int	ret;

	started = 0;
	while (*nb == '0' && nb[1])
		nb++;
	if (*nb == '0')
		ret = print_key(tab, size, "0", &started);
	else
		ret = print_groups(tab, size, nb, &started);
	if (ret)
		ft_putchar('\n');
	return (ret);
}
