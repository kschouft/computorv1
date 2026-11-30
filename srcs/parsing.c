/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keschouf <keschouf42@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 14:09:17 by keschouf          #+#    #+#             */
/*   Updated: 2026/11/30 08:30:46 by keschouf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "computorv1.h"

int fill_exponent(char *str, int *i, int *exp, int *deg)
{
    int nb = 0;
    if (str[*i] < '0' || str[*i] > '9')
        return 1;
    while (str[*i] >= '0' && str[*i] <= '9')
    {
        nb = nb * 10 + (str[*i] - '0');
        *i += 1;
    }
    *exp = nb;
    if (nb > *deg)
        *deg = nb;
    return 0;
}

int get_exponent(char *str, int *i, int *exp, int *deg)
{
    *i += 1;
    skip_spaces(str, i);
    if (str[*i] == '^')
    {
        *i += 1;
        skip_spaces(str, i);
        return (fill_exponent(str, i, exp, deg));
    }
    if (str[*i] == '=' || str[*i] == '\0'
        || str[*i] == '+' || str[*i] == '-')
    {
        *exp = 1;
        if (*deg < 1)
            *deg = 1;
        return 0;
    }
    return 1;
}

int fill_number(char* str, int* i, double* nbr)
{
    double nb = 0;
    double divisor = 10;
    if (str[*i] < '0' || str[*i] > '9')
        return 1;
    while (str[*i] >= '0' && str[*i] <= '9')
    {
        nb = nb * 10 + (str[*i] - '0');
        *i += 1;
    }
    if (str[*i] == '.')
    {
        *i += 1;
        if (str[*i] < '0' || str[*i] > '9')
            return 1;
        while (str[*i] >= '0' && str[*i] <= '9')
        {
            nb += (str[*i] - '0') / divisor;
            divisor *= 10;
            *i += 1;
        }
    }
    *nbr = nb;
    return 0;
}

int fill_node(char* str, int* i, t_struct* curr, int* deg)
{
    curr->op = '+';
    if (str[*i] == '+' || str[*i] == '-')
    {
        curr->op = str[*i];
        *i += 1;
    }
    skip_spaces(str, i);
    if (fill_number(str, i, &curr->nb))
        return 1;  
    if (curr->op == '-')
        curr->nb = -curr->nb;  
    skip_spaces(str, i);
    if (str[*i] == '\0' || str[*i] == '=')
    {
        curr->exp = 0;
        return 0;
    }
    if (str[*i] != '*')
        return 1;
    *i += 1;
    skip_spaces(str, i);
    if (str[*i] != 'X')
        return 1;
    if (get_exponent(str, i, &curr->exp, deg))
        return 1;
    return 0;    
}

int parser(char* src, t_struct** left, t_struct** right, int* deg)
{
    int i = 0;
    t_struct* head = NULL;
    t_struct** curr = left;
    bool equal_flag = false;

    while (src[i])
    {
        skip_spaces(src, &i);
        if (!src[i])
            break;
        if (src[i] == '=')
        {
            if (equal_flag || !(*curr))
            {
                (*curr) = head;
                return 1;
            }
            (*curr) = head;
            curr = right;
            head = NULL;
            equal_flag = true;
            i++;
        }
        else if ((src[i] >= '0' && src[i] <= '9') || src[i] == '+' || src[i] == '-')
        {
            if (!(*curr))
            {
                (*curr) = malloc(sizeof(t_struct));
                if (!(*curr))
                    return 1;
                head = (*curr);
                (*curr)->prev = NULL;
                (*curr)->next = NULL;
            }
            else
            {
                (*curr)->next = malloc(sizeof(t_struct));
                if (!(*curr)->next)
                {
                    (*curr) = head;
                    return 1;
                }
                (*curr)->next->prev = (*curr);
                (*curr) = (*curr)->next;
                (*curr)->next = NULL;
            }
            if (fill_node(src, &i, *curr, deg))
            {
                (*curr) = head;
                return 1;
            }
        }
        else
        {
            (*curr) = head;
            return 1;
        }
    }
    if (!equal_flag || !(*curr))
    {
        (*curr) = head;
        return 1;
    }
    (*curr) = head;
    return 0;
}