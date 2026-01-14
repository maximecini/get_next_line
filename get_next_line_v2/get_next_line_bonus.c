/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rcini-ha <rcini-ha@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/01 08:59:07 by rcini-ha          #+#    #+#             */
/*   Updated: 2025/02/01 08:59:07 by rcini-ha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "get_next_line_bonus.h"

static char	*ft_strjoin(char *s1, char *s2, int f1, int f2)
{
	int		len_s1;
	int		len_s2;
	char	*new_s;

	if (!s1 && !s2)
		return (NULL);
	if (!s1 && !s1[0])
		return (ft_strdup(s2));
	if (!s2 && !s2[0])
		return (ft_strdup(s1));
	len_s1 = ft_strlen(s1);
	len_s2 = ft_strlen(s2);
	new_s = (char *)malloc((len_s1 + len_s2 + 1) * sizeof(char));
	if (!new_s)
		return (NULL);
	ft_strlcpy(new_s, s1, len_s1 + 1);
	ft_strlcat(new_s, s2, len_s1 + len_s2 + 1);
	if (f1)
		free(s1);
	if (f2)
		free(s2);
	return (new_s);
}

static char	*copy_next_line(char buffer[BUFFER_SIZE], char tmp[BUFFER_SIZE])
{
	char	*temp;

	temp = ft_strchr(buffer, '\n');
	if (temp)
	{
		ft_strlcpy(tmp, temp + 1, BUFFER_SIZE);
		return (tmp);
	}
	return (NULL);
}

static char	*get_line(char buffer[BUFFER_SIZE + 1], char **line, int fd)
{
	int	i;
	int	bytes_read;

	if (!*line)
		return (NULL);
	i = 1;
	while (i && (!ft_strchr(*line, '\n')))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free(*line), NULL);
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		*line = ft_strjoin(*line, buffer, 1, 0);
		if (!*line)
			return (NULL);
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	return (*line);
}

static char	*print_line(char *line)
{
	char	*tmp;
	int		i;
	int		j;

	i = 0;
	while (line[i] && line[i] != '\n')
	{
		i++;
	}
	if (line[i] == '\n')
		i++;
	tmp = malloc((i + 1) * sizeof(char));
	if (!tmp)
		return (free(line), NULL);
	j = 0;
	while (j < i)
	{
		tmp[j] = line[j];
		j++;
	}
	tmp[i] = '\0';
	free(line);
	return (tmp);
}

char	*get_next_line(int fd)
{
	static char	rmd[FD_MAX][BUFFER_SIZE + 1];
	char		*line;

	if (fd > FD_MAX || fd < 0)
		return (NULL);
	if (rmd[fd][0])
	{
		line = ft_strdup(rmd[fd]);
		if (line && !ft_strchr(line, '\n'))
			rmd[fd][0] = '\0';
	}
	else
		line = ft_strdup("\0");
	line = get_line(rmd[fd], &line, fd);
	rmd[fd][0] = '\0';
	if (!line)
		return (free(line), rmd[fd][0] = '\0', NULL);
	copy_next_line(line, rmd[fd]);
	line = print_line(line);
	if (!line || !line[0])
		return (free(line), rmd[fd][0] = '\0', NULL);
	return (line);
}

// int main()
// {
// 	int 	fd;
// 	int 	fd2;
// 	char	*line;

// 	// fd = open("get_next_line.h", O_RDONLY);
// 	// fd2 = open("get_next_line.c", O_RDONLY);

// 	// while (1)
// 	// {
// 	// 	line = get_next_line(fd);
// 	// 	printf("1>%s", line);
// 	// 	if (!line)
// 	// 		break ;
// 	// 	free(line);
// 	// }
// 	// while (1)
// 	// {
// 	// 	line = get_next_line(fd2);
// 	// 	printf("2>%s", line);
// 	// 	if (!line)
// 	// 		break ;
// 	// 	free(line);
// 	// }
// 	// close (fd);
// 	// close (fd2);
// 	fd = open("get_next_line.h", O_RDONLY);
// 	fd2 = open("get_next_line.c", O_RDONLY);
// 	fd2 = dup2(fd2, 100);
// 	fd2 = 100;
// 	while (1)
// 	{
// 		line = get_next_line(fd);
// 		printf("1>%s", line);
// 		free(line);
// 		line = get_next_line(fd2);
// 		printf("2>%s", line);
// 		if (!line)
// 			break ;
// 		free(line);
// 	}
// }