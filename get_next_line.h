/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: julbarri <julbarri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:41:15 by julbarri          #+#    #+#             */
/*   Updated: 2026/12/05 22:09:02 by julbarri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/**
 * @file get_next_line.h
 * @brief Read a file descriptor one line at a time.
 *
 * Both macros below can be overridden at compile time:
 * @code
 * cc -D BUFFER_SIZE=42 -D "SEP=';'" get_next_line.c get_next_line_utils.c
 * @endcode
 */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

/** @brief Character that ends a line (default: newline). */
# ifndef SEP
#  define SEP '\n'
# endif

/** @brief Number of bytes read by each call to read(). */
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stdlib.h>
# include <unistd.h>

/* get_next_line.c */
char	*get_next_line(int fd);
char	*ft_free_all(char *s1, char *s2);
char	*ft_read_save(int fd, char *save);
char	*ft_extract_line(char *save);
char	*ft_update_save(char *save);

/* get_next_line_utils.c */
size_t	ft_strlen(const char *str);
char	*ft_strchr(char *s, char c);
char	*ft_strcpy(char *dest, const char *src);
char	*ft_substr(char const *s, size_t start, size_t len);
char	*ft_strjoinfree(char *save, const char *buf);

#endif
