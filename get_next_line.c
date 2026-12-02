/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaoui <mdaoui@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:16:54 by mdaoui            #+#    #+#             */
/*   Updated: 2026/12/02 18:05:22 by mdaoui           ###   ########.fr       */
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
    int bytes_read;
    char *buffer;

    buffer = malloc(BUFFER_SIZE + 1);
    if (!buffer)
        return (free(stash), NULL);
    char *new_stash;

    while (!ft_strchr(stash, '\n'))
    {
        bytes_read = read(fd, buffer, BUFFER_SIZE);
        if (bytes_read == -1)
        {
            free(buffer);
            free(stash);
            return (NULL);
        }
        if (bytes_read == 0)
            break;
        buffer[bytes_read] = '\0';
        new_stash = ft_strjoin(stash, buffer);
        if (!new_stash)
        {
            free(buffer);
            free(stash);
            return (NULL);
        }
        free(stash);
        stash = new_stash;
    }
    free(buffer);
    return (stash);
}

char *get_next_line(int fd)
{
    static char *stash;
    char *line;
    char *remaining;

    if (fd < 0 || BUFFER_SIZE <= 0)
        return (NULL);

    stash = read_and_save(fd, stash);

    if (!stash)
        return (NULL);
    if (!stash[0])
    {
        free(stash);
        stash = NULL;
        return (NULL);
    }
    line = extract_line(stash);
    if (!line)
    {
        free(stash);
        stash = NULL;
        return (NULL);
    }
    remaining = extract_remaining(stash);
    if (ft_strchr(stash, '\n') && ft_strchr(stash, '\n')[1] && !remaining)
    {
        free(line);
        free(stash);
        stash = NULL;
        return (NULL);
    }
    free(stash);
    stash = remaining;
    return (line);
}
