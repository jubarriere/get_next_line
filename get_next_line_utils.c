/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: julbarri <julbarri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:05:32 by julbarri          #+#    #+#             */
/*   Updated: 2026/11/30 22:59:19 by julbarri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/**
 * @file get_next_line_utils.c
 * @brief String helpers used by get_next_line.
 *
 * All helpers accept a NULL string where it can happen in get_next_line
 * (save is NULL on the first call).
 */

#include "get_next_line.h"

/**
 * @brief Count the characters of a string.
 *
 * @param str String to measure (can be NULL).
 * @return Number of characters before '\0', or 0 if str is NULL.
 */
size_t	ft_strlen(const char *str)
{
	size_t	i;

	if (str == NULL)
		return (0);
	i = 0;
	while (str[i] != '\0')
		i++;
	return (i);
}

/**
 * @brief Find the first occurrence of a character in a string.
 *
 * @param s String to search (can be NULL).
 * @param c Character to find.
 * @return Pointer to the first c in s, or NULL if not found or s is NULL.
 */
char	*ft_strchr(char *s, char c)
{
	size_t	i;

	if (s == NULL)
		return (NULL);
	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] == c)
			return (&s[i]);
		i++;
	}
	return (NULL);
}

/**
 * @brief Copy src into dest, '\0' included.
 *
 * dest must be big enough to hold src.
 *
 * @param dest Destination buffer.
 * @param src  String to copy (can be NULL: dest becomes an empty string).
 * @return dest.
 */
char	*ft_strcpy(char *dest, const char *src)
{
	size_t	i;

	if (src == NULL)
	{
		dest[0] = '\0';
		return (dest);
	}
	i = 0;
	while (src[i] != '\0')
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

/**
 * @brief Copy part of a string into a new allocated string.
 *
 * len is reduced if it goes past the end of s.
 * If start is past the end of s, an empty string is returned.
 *
 * @param s     Source string.
 * @param start Index of the first character to copy.
 * @param len   Maximum number of characters to copy.
 * @return The new string, or NULL if s is NULL or malloc fails.
 */
char	*ft_substr(char const *s, size_t start, size_t len)
{
	char	*sub_str;
	size_t	s_len;
	size_t	i;

	if (s == NULL)
		return (NULL);
	s_len = ft_strlen(s);
	if (start >= s_len)
		len = 0;
	else if (len > s_len - start)
		len = s_len - start;
	sub_str = malloc(sizeof(char) * (len + 1));
	if (sub_str == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		sub_str[i] = s[start + i];
		i++;
	}
	sub_str[i] = '\0';
	return (sub_str);
}

/**
 * @brief Append buf to save in a new string, then free the old save.
 *
 * @param save Current saved text (can be NULL, freed in all cases).
 * @param buf  Text to append (not freed).
 * @return The new string save + buf, or NULL if malloc fails.
 */
char	*ft_strjoinfree(char *save, const char *buf)
{
	size_t	save_len;
	size_t	buf_len;
	char	*dest;

	save_len = ft_strlen(save);
	buf_len = ft_strlen(buf);
	dest = malloc(sizeof(char) * (save_len + buf_len + 1));
	if (dest == NULL)
	{
		free(save);
		return (NULL);
	}
	ft_strcpy(dest, save);
	ft_strcpy(dest + save_len, buf);
	free(save);
	return (dest);
}
