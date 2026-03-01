/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkhattab <wkhattab@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/08 16:06:00 by wkhattab          #+#    #+#             */
/*   Updated: 2024/03/10 15:28:02 by wkhattab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	draw_m_pixel(t_fractal *fractal, int x, int y, double c_im)
{
	double			z_re;
	double			z_im;
	double			temp;
	int				i;
	double			c_re;

	c_re = convert_coord(x, fractal->min_x, 
			fractal->max_x, LENGTH) + fractal->move_x;
	z_re = 0;
	z_im = 0;
	i = 0;
	while (z_re * z_re + z_im * z_im < 2 * 2 && i < fractal->max_iter)
	{
		temp = z_re * z_re - z_im * z_im + c_re;
		z_im = 2 * z_re * z_im + c_im;
		z_re = temp;
		i++;
	}
	if (i < fractal->max_iter)
		my_mlx_pixel_put(&fractal->img, x, y, 
			convert_coord(i, fractal->start_color, fractal->end_color, 100));
	else
		my_mlx_pixel_put(&fractal->img, x, y, 0);
}

void	draw_mandel(t_fractal *fractal)
{
	int		x;
	int		y;
	double	c_im;

	x = 0;
	while (x < WIDTH)
	{
		y = 0;
		while (y < LENGTH)
		{
			c_im = convert_coord(y, fractal->min_y, 
					fractal->max_y, WIDTH) + fractal->move_y;
			draw_m_pixel(fractal, x, y, c_im);
			y++;
		}
		x++;
	}
	mlx_put_image_to_window(fractal->mlx, fractal->win, fractal->img.img, 0, 0);
}

void	draw_j_pixel(t_fractal *fractal, int x, int y, double z_im)
{
	double			temp;
	int				i;
	unsigned int	color;
	double			z_re;

	z_re = convert_coord(x, fractal->min_x, 
			fractal->max_x, LENGTH) + fractal->move_x;
	i = 0;
	while (z_re * z_re + z_im * z_im < 2 * 2 && i < fractal->max_iter)
	{
		temp = z_re * z_re - z_im * z_im + fractal->c_real;
		z_im = 2 * z_re * z_im + fractal->c_imag;
		z_re = temp;
		i++;
	}
	color = convert_coord(i, fractal->start_color, fractal->end_color, 200);
	if (i < fractal->max_iter)
		my_mlx_pixel_put(&fractal->img, x, y, color);
	else
		my_mlx_pixel_put(&fractal->img, x, y, 0);
}

void	draw_julia(t_fractal *fractal)
{
	int		x;
	int		y;
	double	z_im;

	x = 0;
	while (x < WIDTH)
	{
		y = 0;
		while (y < LENGTH)
		{
			z_im = convert_coord(y, fractal->min_y, 
					fractal->max_y, WIDTH) + fractal->move_y;
			draw_j_pixel(fractal, x, y, z_im);
			y++;
		}
		x++;
	}
	mlx_put_image_to_window(fractal->mlx, fractal->win, fractal->img.img, 0, 0);
}

int	main(int argc, char **argv)
{
	t_fractal	fractal;

	if ((argc == 2 && if_same_word(argv[1], "mandelbrot")) 
		|| (argc == 4 && if_same_word(argv[1], "julia") 
			&& check_arg(argv[2]) && check_arg(argv[3])))
	{
		fractal.title = argv[1];
		int_fractal(&fractal);
		hook_event(&fractal);
		if (if_same_word(fractal.title, "julia"))
		{
			fractal.c_real = ft_atod(argv[2]);
			fractal.c_imag = ft_atod(argv[3]);
			draw_julia(&fractal);
		}
		else
			draw_mandel(&fractal);
		mlx_loop(fractal.mlx);
	}
	else
	{
		ft_put_error();
		exit(0);
	}
	return (0);
}
