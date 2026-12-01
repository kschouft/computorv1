/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keschouf <keschouf42@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 14:09:15 by keschouf          #+#    #+#             */
/*   Updated: 2026/11/30 08:18:40 by keschouf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "computorv1.h"

void    final_init(t_final *final, int deg)
{
    int i = 0;
    while (i < deg + 1)
    {
        final[i].nb = 0;
        final[i].exp = i;
        i++;
    }
}

int main(int ac, char **av)
{
    char* str = NULL;
    size_t len = 0;
    ssize_t read;
    if (ac > 2)
        return 1;
    else if (ac == 1)
    {
        read = getline(&str, &len, stdin);
        if (read == -1)
        {
            free(str);
            return(1);
        }
        if (read > 0 && str[read - 1] == '\n')
            str[read - 1] = '\0';
    }
    else    
        str = av[1];
    t_struct*   left = NULL;
    t_struct*   right = NULL;
    int size = 0;
    if (parser(str, &left, &right, &size) || size < 0)
    {
        free_structs(&left, &right);
        if (ac == 1)
        {
            free(str);
            str = NULL;
        }
        return (1);
    }
    if (ac == 1)
    {
        free(str);
        str = NULL;
    }
    if (!calc(left, right, size))
    {
        free_structs(&left, &right);
        return (0);
    }
    return (1);
}