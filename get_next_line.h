/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaoui <mdaoui@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:16:37 by mdaoui            #+#    #+#             */
/*   Updated: 2026/12/02 17:16:14 by mdaoui           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>
#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif
char	*ft_strjoin(char  *s1, char  *s2);
char *ft_strchr( char *str, int c);
size_t ft_strlen(char *s);
char    *get_next_line(int fd);

#endif