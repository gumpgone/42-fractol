/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkhattab <wkhattab@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/08 18:48:55 by wkhattab          #+#    #+#             */
/*   Updated: 2024/03/10 15:10:59 by wkhattab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	int_fractal(t_fractal *fractal)
{
	fractal->mlx = mlx_init();
	if (fractal->mlx == NULL)
		exit(1);
	fractal->win = mlx_new_window(fractal->mlx, WIDTH, LENGTH, fractal->title);
	if (fractal->win == NULL)
	{
		mlx_destroy_window(fractal->mlx, fractal->win);
		free(fractal->mlx);
		exit(1);
	}
	fractal->img.img = mlx_new_image(fractal->mlx, WIDTH, LENGTH);
	fractal->img.addr = mlx_get_data_addr(fractal->img.img, 
			&fractal->img.bits_per_pixel,
			&fractal->img.line_length, &fractal->img.endian);
	fractal->move_x = 0;
	fractal->move_y = 0;
	fractal->max_x = 0.5;
	fractal->min_x = -2;
	fractal->max_y = 1;
	fractal->min_y = -1;
	fractal->scale = 1;
	fractal->max_iter = 20;
	fractal->color = 0;
	fractal->start_color = 0xffffff;
	fractal->end_color = 0xff00;
}

int	check_arg(char *str)
{
	int	i;

	i = 0;
	while ((str[i] <= 13 && str[i] >= 9) || str[i] == 32)
		i++;
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i] >= '0' && str[i] <= '9' && str[i])
		i++;
	if (str[i] == '.' || str[i] == ',')
		i++;
	while (str[i] >= '0' && str[i] <= '9' && str[i])
		i++;
	if (str[i] == '\0')
		return (1);
	return (0);
}

void	hook_event(t_fractal *fractal)
{
	mlx_hook(fractal->win, 17, 0, close_window, fractal);
	mlx_hook(fractal->win, 2, 0, key_press, fractal);
	mlx_mouse_hook(fractal->win, key_mouse, fractal);
}

void	my_mlx_pixel_put(t_img *data, int x, int y, int color)
{
	char	*dst;

	dst = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

void	ft_put_error(void)
{
	write(1, "Error enter :\n./fractol mandelbrot\n./fractol julia <n", 54);
	write(1, "umber_real> <number_imaginary>\n", 31);
}
