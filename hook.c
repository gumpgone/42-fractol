/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkhattab <wkhattab@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/08 18:46:59 by wkhattab          #+#    #+#             */
/*   Updated: 2024/03/10 15:24:11 by wkhattab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	close_window(t_fractal *fractal)
{
	mlx_destroy_window(fractal->mlx, fractal->win);
	free(fractal->mlx);
	exit(1);
	return (0);
}

int	key_press(int keycode, t_fractal *fractal)
{
	if (keycode == ESC_KEY)
		close_window(fractal);
	else if (keycode == RIGHT_ARROW)
		fractal->move_x += (fractal->max_x - fractal->min_x) * 0.05;
	else if (keycode == LEFT_ARROW)
		fractal->move_x -= (fractal->max_x - fractal->min_x) * 0.05;
	else if (keycode == UP_ARROW)
		fractal->move_y -= (fractal->max_y - fractal->min_y) * 0.05;
	else if (keycode == DOWN_ARROW)
		fractal->move_y += (fractal->max_y - fractal->min_y) * 0.05;
	else if (keycode == INCREASE_MAX_ITER)
		fractal->max_iter += 10;
	else if (keycode == LOWER_MAX_ITER)
		fractal->max_iter -= 10;
	else if (keycode == NUMB3)
		fractal->end_color += 0xff * 0xff;
	else if (keycode == NUMB0)
		fractal->start_color -= 0xff * 0xff;
	else if (keycode == NUMB1)
		fractal->end_color -= 0xff * 0xff;
	if (if_same_word(fractal->title, "julia"))
		draw_julia(fractal);
	else
		draw_mandel(fractal);
	return (0);
}

void	zoom_out(double x, double y, t_fractal *fractal)
{
	double	x_zoom;
	double	y_zoom;

	x_zoom = (fractal->max_x - fractal->min_x) * (fractal->scale - 1);
	y_zoom = (fractal->max_y - fractal->min_y) * (fractal->scale - 1);
	fractal->max_x += x_zoom * (1 - x / LENGTH);
	fractal->min_x -= x_zoom * (x / LENGTH);
	fractal->max_y += y_zoom * (1 - y / WIDTH);
	fractal->min_y -= y_zoom * (y / WIDTH);
}

void	zoom_in(double x, double y, t_fractal *fractal)
{
	double	x_zoom;
	double	y_zoom;

	x_zoom = (fractal->max_x - fractal->min_x) * (1 - fractal->scale);
	y_zoom = (fractal->max_y - fractal->min_y) * (1 - fractal->scale);
	fractal->max_x -= x_zoom * (1 - x / LENGTH);
	fractal->min_x += x_zoom * (x / LENGTH);
	fractal->max_y -= y_zoom * (1 - y / WIDTH);
	fractal->min_y += y_zoom * (y / WIDTH);
}

int	key_mouse(int keycode, int x, int y, t_fractal *fractal)
{
	if (keycode == 4)
	{
		fractal->scale *= 1.1;
		zoom_out(x, y, fractal);
		fractal->scale = 1;
	}
	else if (keycode == 5)
	{
		fractal->scale *= 0.9;
		zoom_in(x, y, fractal);
		fractal->scale = 1;
	}
	if (if_same_word(fractal->title, "julia"))
		draw_julia(fractal);
	else
		draw_mandel(fractal);
	return (0);
}
