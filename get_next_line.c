/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlorenzo <mlorenzo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 13:37:25 by mlorenzo          #+#    #+#             */
/*   Updated: 2025/11/17 10:56:17 by mlorenzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_fill(int fd, char *res, char *buff)
{
	ssize_t	red;
	char	*tmp;

	red = 1;
	while (red > 0)
	{
		red = read(fd, buff, BUFFER_SIZE);
		if (red == -1)
		{
			free(res);
			res = NULL;
		}
		else if (red == 0)
			break ;
		buff[red] = '\0';
		if (!res)
			res = ft_strdup("");
		tmp = res;
		res = ft_strjoin(tmp, buff);
		free(tmp);
		tmp = NULL;
		if (ft_strchr(buff, '\n'))
			break ;
	}
	return (res);
}

static char	*make_line(char *buff)
{
	char	*res;
	size_t	i;

	i = 0;
	while (buff[i] && buff[i] != '\n')
		i++;
	if (buff[i] == '\0')
		return (NULL);
	res = ft_substr(buff, i + 1, ft_strlen(buff + i + 1));
	if (!res)
		return (NULL);
	if (*res == '\0')
	{
		free(res);
		res = NULL;
	}
	buff[i + 1] = '\0';
	return (res);
}

char	*get_next_line(int fd)
{
	static char	*res;
	char		*buff;
	char		*line;

	buff = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buff)
		return (NULL);
	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
	{
		free(res);
		free(buff);
		res = NULL;
		buff = NULL;
		return (NULL);
	}
	line = ft_fill(fd, res, buff);
	free(buff);
	if (!line)
		return (NULL);
	res = make_line(line);
	return (line);
}

/* int	main(void)
{
	char	*res;

	res = get_next_line(/home/mlorenzo/Desktop/text.txt);
	printf("%s", res);
	return (0);
} */
