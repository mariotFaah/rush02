#include <stdlib.h>

typedef struct s_entry
{
	char	*key;
	char	*value;
}	t_entry;

int	ft_strcmp(char *s1, char *s2);

char	*get_key(char *line)
{
	char	*key;
	int		size;
	int		i;

	size = 0;
	while (line[size] >= '0' && line[size] <= '9')
		size++;
	key = malloc(size + 1);
	if (key == NULL)
		return (NULL);
	i = 0;
	while (i < size)
	{
		key[i] = line[i];
		i++;
	}
	key[i] = '\0';
	return (key);
}

char	*get_value(char *line)
{
	char	*value;
	int		size;
	int		i;
	int		start;

	i = 0;
	while ((line[i] >= '0' && line[i] <= '9') || line[i] == ':'
		|| line[i] == ' ')
		i++;
	start = i;
	size = 0;
	while (line[start + size] && line[start + size] != '\n')
		size++;
	value = malloc(size + 1);
	if (value == NULL)
		return (NULL);
	i = 0;
	while (i < size)
	{
		value[i] = line[start + i];
		i++;
	}
	value[i] = '\0';
	return (value);
}

char	*find_value(t_entry *tab, int size, char *key)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if (tab[i].key && ft_strcmp(tab[i].key, key) == 0)
			return (tab[i].value);
		i++;
	}
	return (NULL);
}

void	free_dict(t_entry *tab, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		free(tab[i].key);
		free(tab[i].value);
		i++;
	}
	free(tab);
}

void	fill_group(char *grp, char *nb, int n)
{
	int	i;

	i = 0;
	while (i < 3)
	{
		grp[i] = '0';
		i++;
	}
	grp[3] = '\0';
	i = 0;
	while (i < n)
	{
		grp[3 - n + i] = nb[i];
		i++;
	}
}
