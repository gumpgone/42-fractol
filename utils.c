/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkhattab <wkhattab@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/08 18:50:28 by wkhattab          #+#    #+#             */
/*   Updated: 2024/03/10 14:44:25 by wkhattab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	if_same_word(char *s1, char *s2)
{
	int	size1;
	int	size2;
	int	i;

	if (!s1 || !s2)
		return (0);
	size1 = ft_strlen(s1);
	size2 = ft_strlen(s2);
	if (size1 != size2)
		return (0);
	i = 0;
	while (s1[i])
	{
		if (s1[i] != s2[i])
			return (0);
		i++;
	}
	return (1);
}

double	convert_coord(double x, double new_min_x, double new_max_x,
	double old_max_x)
{
	return ((new_max_x - new_min_x) * x 
		/ old_max_x + new_min_x);
}

double	add_float(char *str, int i)
{
	double	res;
	double	r;
	double	ten;

	ten = 10;
	res = 0;
	while (str[i] >= '0' && str[i] <= '9' && str[i])
	{
		r = (str[i] - '0');
		res = res + r / ten;
		ten *= 10;
		i++;
	}
	return (res);
}

double	ft_atod(char *str)
{
	double	nbr;
	int		i;
	int		n;

	i = 0;
	n = 1;
	nbr = 0;
	while ((str[i] <= 13 && str[i] >= 9) || str[i] == 32)
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			n -= 2;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9' && str[i])
	{
		nbr = nbr * 10 + (str[i] - '0');
		i++;
	}
	if (str[i] == '.' || str[i] == ',')
		nbr += add_float(str, ++i);
	return ((double)(nbr * n));
}
