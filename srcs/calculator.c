/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculator.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keschouf <keschouf42@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 14:09:07 by keschouf          #+#    #+#             */
/*   Updated: 2026/11/30 09:20:01 by keschouf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "computorv1.h"

void reduc_frag(double* a, double* b)
{
    if (*a == 0 || *b == 0 || *a != (int)*a || *b != (int)*b)
        return;
    double min = (ft_fabs(*a) < ft_fabs(*b)) ? ft_fabs(*a) : ft_fabs(*b);
    double test = 1;
    double areduc = 0;
    double breduc = 0;
    (void)areduc;
    (void)breduc;
    while (test <= min)
    {
        if ((*a / test == (int)(*a / test)) && (*b / test == (int)(*b / test)))
        {
            areduc = *a / test;
            breduc = *b / test;
        }
        test++;
    }
    *a = areduc;
    *b = breduc;
}

void complexe(t_final* final, double res)
{
    (void)final;
    double a = -final[1].nb;
    double b = 2 * final[2].nb;
    double c = ft_sqrt(-res);
    double d = 2 * final[2].nb;
    reduc_frag(&a, &b);
    reduc_frag(&c, &d);
    for (int i = 0; i <= 1; i++)
    {
        if (a == 0)
            printf("0");
        else if (ft_fabs(a) == ft_fabs(b))
        {
            if (a < 0 || b < 0)
                printf ("-1");
            else
                printf ("1");
        }
        else
        {
            if (b != 1)
                printf("%g/%g", a, b);
            else
                printf("%g", a);
        }
        if (i == 0)
            printf(" + ");
        else
            printf(" - ");
        if (c == d)
            printf("i\n");
        else if (d != 1)
            printf("%gi/%g\n", c, d);
        else
            printf("%gi\n", c);
    }
}

void discriminant(t_final* final)
{
    double res;
    res = ((final[1].nb *  final[1].nb) - (4 * final[2].nb * final[0].nb));
    if (res > 0)
    {
        printf ("Discriminant is strictly positive, the two solutions are:\n");
        printf ("%g\n", ((-(final[1].nb)) - ft_sqrt(res)) / (2 * final[2].nb));
        printf ("%g\n", ((-(final[1].nb)) + ft_sqrt(res)) / (2 * final[2].nb));
    }
    else if (res == 0)
    {
        printf("Discriminant is null, the solution is:\n");
        printf ("%g\n", (-(final[1].nb) / (2 * final[2].nb)));  
    }
    else
    {
        printf("Discriminant is strictly negative, the two complex solutions are:\n");
        complexe(final, res);
    }
}

int reduc_deg(t_final* final, int deg)
{
    int i = 0;
    int lvl = 0;
    while (i <= deg)
    {
        if (final[i].nb != '0')
            lvl++;
        i++;
    }
    return deg;
}

void solution(t_final* final, int deg)
{
    int lvl = reduc_deg(final, deg);
    if (lvl == 0)
    {
        if (final[0].nb != 0)
            printf("No solution.\n");
        else
            printf("Any real number is a solution.\n");
    }
    else if (lvl == 1)
    {
        printf("The solution is:\n");
        printf("%g\n", -(final[0].nb / final[1].nb));
    }
    else if (lvl == 2)
        discriminant(final);
    else
        printf("The polynomial degree is strictly greater than 2, I can't solve.\n");
}

int     get_deg(t_final* final, int size)
{
    int i = 0;
    int deg = final[0].exp;
    while (i <= size)
    {
        if (final[i].nb != 0 && final[i].exp > deg)
            deg = final[i].exp;
        i++;
    }
    return deg;
}

void    reduc_form(t_final* final, int size)
{
    int i = 0;
    double tmp = 0;
    bool flag = false;
    int deg = get_deg(final, size);
    printf("Reduced form: ");
    while (i <= size)
    {
        if (final[i].nb != 0)
        {
            if (flag == false)
            {
                if (final[i].nb < 0)
                    tmp -= final[i].nb;
                printf("%g * X^%d", final[i].nb, final[i].exp);
                flag = true;
                tmp = 0;
            }
            else
            {
                if (final[i].nb < 0)
                {
                    tmp -= final[i].nb;
                    printf(" - ");
                }
                else
                {
                    tmp = final[i].nb;
                    printf(" + ");
                }
                printf("%g * X^%d", tmp, final[i].exp);
                tmp = 0;
            }
        }
        i++;
    }
    printf(" = 0\n");
    if (deg != 0)
        printf("Polynomial degree : %d\n", deg);
    solution(final, deg);
}

int    calc(t_struct *left, t_struct *right, int size)
{
    t_final *final = malloc(sizeof(t_final) * (size + 1));
    if (!final)
        return (1);
    int pos = 0;
    final_init(final, size);
    while (left)
    {
        pos = left->exp;
        final[pos].nb += left->nb;
        left = left->next;
    }
    while (right)
    {
        pos = right->exp;
        final[pos].nb -= right->nb;
        right = right->next;
    }
    reduc_form(final, size);
    free(final);
    return (0);
}
