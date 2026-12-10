/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: julbarri <julbarri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:40:26 by julbarri          #+#    #+#             */
/*   Updated: 2026/12/10 11:58:19 by julbarri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/**
 * @file get_next_line.c
 * @brief Return a file descriptor's content one line per call.
 *
 * A static string, save, keeps what was read but not returned yet.
 * Each call: read until save holds a full line, cut the line out of save,
 * keep the rest for the next call.
 */

#include "get_next_line.h"

/**
 * @brief Free two strings and return NULL (shortcut for error cases).
 *
 * free(NULL) does nothing, so either pointer can be NULL.
 *
 * @return Always NULL.
 */
char	*ft_free_all(char *s1, char *s2)
{
	free(s1);
	free(s2);
	return (NULL);
}

/**
 * @brief Read the file piece by piece and add each piece to save,
 *        until save contains a full line or the file is finished.
 *
 * Reads BUFFER_SIZE bytes at a time. Stops as soon as a full line is
 * available, so the whole file is never read at once.
 *
 * @param fd   File descriptor to read from.
 * @param save Text left from the previous call (can be NULL).
 * @return The filled save, or NULL on end of file (nothing left),
 *         read error or malloc failure. save is freed in those cases.
 */
char	*ft_read_save(int fd, char *save)
{
	char	*buffer;
	int		bytes_read;

	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (buffer == NULL)
		return (ft_free_all(save, buffer));
	bytes_read = 1;
	while (ft_strchr(save, SEP) == NULL && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (ft_free_all(save, buffer));
		buffer[bytes_read] = '\0';
		save = ft_strjoinfree(save, buffer);
		if (save == NULL)
			return (ft_free_all(buffer, NULL));
	}
	free(buffer);
	if (save[0] == '\0')
		return (ft_free_all(save, NULL));
	return (save);
}

/**
 * @brief Copy the first line of save, separator included.
 *
 * If save has no separator (last line of the file), the whole save
 * is returned. save is not modified.
 *
 * @param save Text holding at least one line.
 * @return The new line, or NULL if malloc fails.
 */
char	*ft_extract_line(char *save)
{
	char	*sep;
	size_t	len;
	char	*line;

	sep = ft_strchr(save, SEP);
	if (sep != NULL)
		len = sep - save + 1;
	else
		len = ft_strlen(save);
	line = ft_substr(save, 0, len);
	return (line);
}

/**
 * @brief Keep only what comes after the first separator, free the old save.
 *
 * Only called when something is left after the line, so save always
 * holds a separator here. The NULL check is a safety net.
 *
 * @param save Text holding a separator followed by at least one character.
 * @return The rest of save, or NULL if malloc fails.
 */
char	*ft_update_save(char *save)
{
	char	*sep;
	char	*rest;
	size_t	start;
	size_t	len;

	sep = ft_strchr(save, SEP);
	if (sep == NULL)
		return (ft_free_all(save, NULL));
	start = sep - save + 1;
	len = ft_strlen(save) - start;
	rest = ft_substr(save, start, len);
	free(save);
	return (rest);
}

/**
 * @brief Return the next line read from a file descriptor.
 *
 * Steps: read until a full line is in save, extract the line,
 * then keep the rest in save for the next call (or free save if
 * nothing is left).
 *
 * @param fd File descriptor to read from (must already be open).
 * @return The next line, separator included (the caller must free it),
 *         or NULL at end of file, on error or on malloc failure.
 */
char	*get_next_line(int fd)
{
	static char	*save;
	char		*line;
	int			has_rest;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	save = ft_read_save(fd, save);
	if (save == NULL)
		return (NULL);
	line = ft_extract_line(save);
	if (line == NULL)
	{
		save = ft_free_all(save, NULL);
		return (NULL);
	}
	has_rest = 0;
	if (save[ft_strlen(line)] != '\0')
		has_rest = 1;
	if (has_rest == 1)
	{
		save = ft_update_save(save);
		if (save == NULL)
			return (ft_free_all(line, NULL));
	}
	else
		save = ft_free_all(save, NULL);
	return (line);
}
