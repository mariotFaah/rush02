#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

typedef struct s_entry
{
	char	*key;
	char	*value;
}	t_entry;

char	*get_key(char *line);
char	*get_value(char *line);

int	get_size(char *pathname)
{
	int		fd;
	char	tmp[128];
	ssize_t	total;
	ssize_t	count;

	total = 0;
	fd = open(pathname, O_RDONLY);
	if (fd < 0)
		return (-1);
	count = read(fd, tmp, 128);
	while (count > 0)
	{
		total += count;
		count = read(fd, tmp, 128);
	}
	close(fd);
	return (total);
}

char	*read_file(char *pathname)
{
	int		fd;
	char	*buffer;
	int		size;

	size = get_size(pathname);
	if (size < 0)
		return (NULL);
	fd = open(pathname, O_RDONLY);
	if (fd < 0)
		return (NULL);
	buffer = malloc(size + 1);
	if (buffer == NULL)
	{
		close(fd);
		return (NULL);
	}
	read(fd, buffer, size);
	buffer[size] = '\0';
	close(fd);
	return (buffer);
}

int	count_lines(char *str)
{
	int	count;

	count = 0;
	while (*str)
	{
		if (*str == '\n')
			count++;
		str++;
	}
	return (count);
}

char	*next_line(char *str)
{
	while (*str && *str != '\n')
		str++;
	if (*str == '\0')
		return (NULL);
	str++;
	if (*str == '\0')
		return (NULL);
	return (str);
}

t_entry	*parse_dict(char *dict, int *size)
{
	t_entry	*tab;
	char	*line;
	int		i;

	tab = malloc((count_lines(dict) + 1) * sizeof(t_entry));
	if (tab == NULL)
		return (NULL);
	line = dict;
	i = 0;
	while (line)
	{
		tab[i].key = get_key(line);
		tab[i].value = get_value(line);
		line = next_line(line);
		i++;
	}
	*size = i;
	return (tab);
}
