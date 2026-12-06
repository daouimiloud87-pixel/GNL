/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaoui <mdaoui@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 19:22:35 by mdaoui            #+#    #+#             */
/*   Updated: 2026/12/06 09:56:19 by mdaoui           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char *extract_line(char *str)
{
     char *line;
    size_t len;
    size_t i;
    
    if (!str)
        return(NULL);
    len = 0;
    while(str[len] && str[len] != '\n')
        len++;
    if(str[len] == '\n')
        len++;    
    line = malloc(len + 1);
    if (!line)
        return(NULL);
    i = 0;
    while(i < len)
    {
       line[i] = str[i];
       i++;
    }    
    line[i] = '\0';
    return(line);
}

char    *extract_remaining(char *str)
{
    char    *remaining;
    size_t  start;
    size_t  len;
    size_t  j;

    if (!str)
        return (NULL);
    start = 0;
    while (str[start] && str[start] != '\n')
        start++;
    if (str[start] == '\0')
        return (NULL);
    start++;
    len = 0;
    while (str[start + len])
        len++;
    if (len == 0)
        return (NULL);
    remaining = malloc(len + 1);
    if (!remaining)
        return (NULL);
    j = 0;
    while (j < len)
    {
        remaining[j] = str[start + j];
        j++;
    }
    remaining[j] = '\0';
    return (remaining);
}

char    *read_and_save(int fd, char *save)
{
    char    *buffer;
    char    *tmp;
    int     bytes_read;
    int     found;

    buffer = malloc(BUFFER_SIZE + 1);
    if (!buffer)
        return (free(save), NULL);
    found = (save && ft_strchr(save, '\n') != NULL);
    while (!found)
    {
        bytes_read = read(fd, buffer, BUFFER_SIZE);
        if (bytes_read < 0)
            return (free(buffer), free(save), NULL);
        if (bytes_read == 0)
            break ;
        buffer[bytes_read] = '\0';
        found = (ft_strchr(buffer, '\n') != NULL);
        tmp = ft_strjoin(save, buffer);
        free(save);
        if (!tmp)
            return (free(buffer), NULL);
        save = tmp;
    }
    free(buffer);
    return (save);
}
char    *get_next_line(int fd)
{
    static char *save[OPEN_MAX];
    char        *line;
    char        *tmp;

    if (fd < 0 || fd >= OPEN_MAX || BUFFER_SIZE <= 0)
        return (NULL);
    save[fd] = read_and_save(fd, save[fd]);
    if (!save[fd])
        return (NULL);
    line = extract_line(save[fd]);
    if (!line)
        return (free(save[fd]), save[fd] = NULL, NULL);
    tmp = extract_remaining(save[fd]);
    free(save[fd]);
    save[fd] = tmp;
    return (line);
}