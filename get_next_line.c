/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaoui <mdaoui@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:16:54 by mdaoui            #+#    #+#             */
/*   Updated: 2026/12/03 12:16:18 by mdaoui           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char *extract_line(char *str)
{
    char *line;
    size_t len;
    size_t i;

    if (!str)
        return (NULL);
    len = 0;
    while (str[len] && str[len] != '\n')
        len++;
    if (str[len] == '\n')
        len++;
    line = malloc(len + 1);
    if (!line)
        return (NULL);
    i = 0;
    while (i < len)
    {
        line[i] = str[i];
        i++;
    }
    line[i] = '\0';
    return (line);
}

char *extract_remaining(char *str)
{
    char *remaining;
    size_t len;
    size_t i;
    size_t start;
    size_t j;

    if (!str)
        return (NULL);
    i = 0;
    while (str[i] && str[i] != '\n')
        i++;
    if (str[i] == '\0')
        return (NULL);
    start = i + 1;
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

char *read_and_save(int fd, char *stash)
{
    char    *buffer;
    char    *tmp;
    int     bytes_read;
    int     found;

    buffer = malloc((size_t)BUFFER_SIZE + 1);
    if (!buffer)
        return (free(stash), NULL);
    found = (stash && ft_strchr(stash, '\n') != NULL);
    while (!found)
    {
        bytes_read = read(fd, buffer, BUFFER_SIZE);
        if (bytes_read < 0)
            return (free(buffer), free(stash), NULL);
        if (bytes_read == 0)
            break ;
        buffer[bytes_read] = '\0';
        found = (ft_strchr(buffer, '\n') != NULL);
        tmp = ft_strjoin(stash, buffer);
        free(stash);
        if (!tmp)
            return (free(buffer), NULL);
        stash = tmp;
    }
    free(buffer);
    return (stash);
}

char    *update_stash(char *stash)
{
    char    *remaining;

    remaining = extract_remaining(stash);
    free(stash);
    return (remaining);
}

char    *get_next_line(int fd)
{
    static char *stash;
    char        *line;

    if (fd < 0 || BUFFER_SIZE <= 0)
        return (NULL);
    stash = read_and_save(fd, stash);
    if (!stash || !stash[0])
        return (free(stash), stash = NULL, NULL);
    line = extract_line(stash);
    if (!line)
        return (free(stash), stash = NULL, NULL);
    stash = update_stash(stash);
    if (!stash && !line)
        return (NULL);
    return (line);
}