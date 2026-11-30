/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keschouf <keschouf42@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 14:09:14 by keschouf          #+#    #+#             */
/*   Updated: 2026/11/27 14:09:15 by keschouf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "computorv1.h"

void show_struct(t_struct *left, t_struct *right)
{
    printf("left\n");
    while (left)
    {
        printf("%f\n", left->nb);
        left = left->next;
    }
    printf("right\n");
    while (right)
    {
        printf("%f\n", right->nb);
        right = right->next;
    }   
}