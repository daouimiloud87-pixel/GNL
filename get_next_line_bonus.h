/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaoui <mdaoui@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 18:23:11 by mdaoui            #+#    #+#             */
/*   Updated: 2026/12/06 09:47:39 by mdaoui           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS
#define GET_NEXT_LINE_BONUS

#include<unistd.h>
#include<stdlib.h>

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 42
#endif
 
#ifndef OPEN_MAX
#define OPEN_MAX 1024
#endif
char *ft_strchr(char *s, int c);
size_t  ft_strlen(char *s);
char    *ft_strjoin(char *s1, char *s2);
char    *get_next_line(int fd);

#endif