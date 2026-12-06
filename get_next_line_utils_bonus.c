/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaoui <mdaoui@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 18:39:07 by mdaoui            #+#    #+#             */
/*   Updated: 2026/12/06 09:53:03 by mdaoui           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t  ft_strlen(char *s)
{
    int i;

    i = 0;
    while(s[i])
        i++;
    return(i);    
}

char *ft_strchr(char *s, int c)
{
    int i;
    
    if (!s)
        return(NULL);
    i = 0;
    while(s[i])
    {
        if(s[i] == (char)c)
            return(&s[i]);
        i++;
    }
    if((char)c == '\0')
        return(&s[i]);
    return(NULL);  
}

char    *ft_strjoin(char *s1, char *s2)
{
    char *str;
    size_t  i;
    size_t  j;
    
    if (!s1)
		s1 = "";
	if (!s2)
		return (NULL);
    str = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
    if (!str)
        return(NULL);
    i = 0;
    while(s1[i])
    {
        str[i] = s1[i];
        i++;
    }
    
    j = 0;
    while(s2[j])
    {
        str[i + j] = s2[j];
        j++;
    }
    str[i +j] = '\0';
    return(str);
}
