#include <stdlib.h>

typedef struct s_entry
{
	char	*key;
	char	*value;
}	t_entry;

int		print_key(t_entry *tab, int size, char *key, int *started);
void	fill_group(char *grp, char *nb, int n);
int		ft_strcmp(char *s1, char *s2);
int		ft_strlen(char *str);

int	print_tens(t_entry *tab, int size, char *g, int *started)
{
	char	key[3];

	if (g[0] == '1')
	{
		key[0] = '1';
		key[1] = g[1];
		key[2] = '\0';
		return (print_key(tab, size, key, started));
	}
	if (g[0] >= '2')
	{
		key[0] = g[0];
		key[1] = '0';
		key[2] = '\0';
		if (!print_key(tab, size, key, started))
			return (0);
	}
	if (g[1] == '0')
		return (1);
	key[0] = g[1];
	key[1] = '\0';
	return (print_key(tab, size, key, started));
}

int	print_group(t_entry *tab, int size, char *g, int *started)
{
	char	key[2];

	if (g[0] != '0')
	{
		key[0] = g[0];
		key[1] = '\0';
		if (!print_key(tab, size, key, started)
			|| !print_key(tab, size, "100", started))
			return (0);
	}
	return (print_tens(tab, size, g + 1, started));
}

char	*make_scale(int zeros)
{
	char	*s;
	int		i;

	s = malloc(zeros + 2);
	if (s == NULL)
		return (NULL);
	s[0] = '1';
	i = 1;
	while (i <= zeros)
	{
		s[i] = '0';
		i++;
	}
	s[i] = '\0';
	return (s);
}

int	print_scale(t_entry *tab, int size, int left, int *started)
{
	char	*key;
	int		ret;

	if (left == 0)
		return (1);
	key = make_scale(left * 3);
	if (key == NULL)
		return (0);
	ret = print_key(tab, size, key, started);
	free(key);
	return (ret);
}

int	print_groups(t_entry *tab, int size, char *nb, int *started)
{
	char	grp[4];
	int		left;
	int		n;

	n = ft_strlen(nb);
	left = (n - 1) / 3;
	n = n - left * 3;
	while (left >= 0)
	{
		fill_group(grp, nb, n);
		if (ft_strcmp(grp, "000") != 0)
		{
			if (!print_group(tab, size, grp, started)
				|| !print_scale(tab, size, left, started))
				return (0);
		}
		nb += n;
		n = 3;
		left--;
	}
	return (1);
}
