/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaoui <mdaoui@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 09:02:07 by mdaoui            #+#    #+#             */
/*   Updated: 2026/12/06 09:47:46 by mdaoui           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line_bonus.h"

int main(void)
{
    int     fd1;
    int     fd2;
    char    *line;

    fd1 = open("file1.txt", O_RDONLY);
    fd2 = open("file2.txt", O_RDONLY);
    if (fd1 < 0 || fd2 < 0)
        return (1);

    line = get_next_line(fd1);
    printf("FD1: %s", line);
    free(line);

    line = get_next_line(fd2);
    printf("FD2: %s", line);
    free(line);

    line = get_next_line(fd1);
    printf("FD1: %s", line);
    free(line);

    line = get_next_line(fd2);
    printf("FD2: %s", line);
    free(line);

    close(fd1);
    close(fd2);
    return (0);
}