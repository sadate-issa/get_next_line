/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saissa-m <saissa-m@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 20:38:01 by saissa-m          #+#    #+#             */
/*   Updated: 2026/02/07 14:38:19 by saissa-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_strjoin_and_free(char *s1, char *s2)
{
	char	*new_str;

	if (!s1)
		return (ft_strdup(s2));
	new_str = ft_strjoin(s1, s2);
	free(s1);
	return (new_str);
}

static char	*read_and_fill_tmp(int fd, char *tmp)
{
	char	buff[BUFFER_SIZE + 1];
	int		ret_read;

	ret_read = 1;
	buff[0] = '\0';
	while (ret_read > 0 && (!tmp || !ft_strchr(tmp, '\n')))
	{
		ret_read = read(fd, buff, BUFFER_SIZE);
		if (ret_read < 0)
		{
			free(tmp);
			return (NULL);
		}
		if (ret_read > 0)
		{
			buff[ret_read] = '\0';
			tmp = ft_strjoin_and_free(tmp, buff);
		}
	}
	return (tmp);
}

static char	*extract_line(char *tmp)
{
	int		i;
	char	*line;

	i = 0;
	if (!tmp || !tmp[0])
		return (NULL);
	while (tmp[i] && tmp[i] != '\n')
		i++;
	if (tmp[i] == '\n')
		i++;
	line = ft_substr(tmp, 0, i);
	return (line);
}

static char	*clean_tmp(char *tmp)
{
	int		i;
	char	*new_tmp;

	i = 0;
	while (tmp[i] && tmp[i] != '\n')
		i++;
	if (!tmp[i])
	{
		free(tmp);
		return (NULL);
	}
	new_tmp = ft_substr(tmp, i + 1, ft_strlen(tmp) - i);
	free(tmp);
	return (new_tmp);
}

char	*get_next_line(int fd)
{
	static char	*tmp;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	tmp = read_and_fill_tmp(fd, tmp);
	if (!tmp)
		return (NULL);
	line = extract_line(tmp);
	if (!line)
	{
		free(tmp);
		tmp = NULL;
		return (NULL);
	}
	tmp = clean_tmp(tmp);
	return (line);
}
/* #include <stdio.h>

int	main(void)
{
 	int	fd;
	char	*line;

	fd = open("text.txt", O_RDONLY);
	if (fd == -1)
	{
		printf("fd error : 1\n");
		return (1);
	}
	line = get_next_line(fd);
	while (line != NULL)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
} */
