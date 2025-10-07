/* ************************************************************************** */
/*																			*/
/*														:::		::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*													+:+ +:+			+:+		*/
/*   By: kabu-zee <marvin@42.fr>					+#+  +:+		+#+		*/
/*												+#+#+#+#+#+   +#+			*/
/*   Created: 2024/10/11 16:26:54 by kabu-zee			#+#	#+#				*/
/*   Updated: 2024/10/12 17:16:26 by kabu-zee         ###   ########.fr       */
/*																			*/
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <string.h>

char	*remainder_buf(char *read_buf, char *line)
{
	int		len_read;
	int		len_line;
	char	*remain_lines;

	len_read = ft_strlen(read_buf);
	len_line = ft_strlen(line);
	if (read_buf[len_line] == '\0')
		return (free(read_buf), NULL);
	remain_lines = ft_substr(read_buf, len_line, (len_read - len_line));
	remain_lines[len_read - len_line] = '\0';
	free(read_buf);
	return (remain_lines);
}

char	*extract_line(char *read_buf)
{
	char	*line;
	size_t	i;

	i = 0;
	while (read_buf[i] != '\0' && read_buf[i] != '\n')
		i++;
	line = (char *)malloc(i + 2);
	if (!line)
		return (free(read_buf), NULL);
	i = 0;
	while (read_buf[i] != '\n' && read_buf[i] != '\0')
	{
		line[i] = read_buf[i];
		i++;
	}
	if (read_buf[i] == '\n')
	{
		line[i] = '\n';
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*read_until_next_line(int fd, char *savedbuf)
{
	char	*buf;
	ssize_t	readbytes;
	char	*tmp;
	char	*cp_savedbuf;

	cp_savedbuf = savedbuf;
	buf = (char *)malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	buf[0] = '\0';
	while (!ft_strchr(buf, '\n'))
	{
		readbytes = read(fd, buf, BUFFER_SIZE);
		if (readbytes == 0)
			break ;
		if (readbytes < 0)
			return (free(buf), NULL);
		buf[readbytes] = '\0';
		tmp = ft_strjoin(cp_savedbuf, buf);
		free(cp_savedbuf);
		cp_savedbuf = tmp;
	}
	free(buf);
	return (cp_savedbuf);
}

char	*get_next_line(int fd)
{
	static char	*savedbuf;
	char		*line;
	char		*read_buf;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		return (NULL);
	}
	if (savedbuf == NULL)
	{
		savedbuf = (char *)malloc(1);
		if (!savedbuf)
			return (NULL);
		*savedbuf = '\0';
	}
	read_buf = read_until_next_line(fd, savedbuf);
	if (!read_buf || (savedbuf == read_buf && !savedbuf[0]))
		return (free(savedbuf), savedbuf = NULL);
	line = extract_line(read_buf);
	savedbuf = remainder_buf(read_buf, line);
	return (line);
}
/*
 int main(void) {
      int fd;
      char *line;

      fd = open("text.txt", O_RDONLY);
      if (fd < 0) {
          perror("Error opening file");
          return (1); // Return with an error code
      }

      while((line = get_next_line(fd)) != NULL) {
          printf("%s", line); // Print the line
          free(line); // Free the allocated memory for the line
      }

      close(fd); // Close the file descriptor
      return (0); // Successful execution
	get_next_line(3);
 }
 */
