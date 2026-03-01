/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkhattab <wkhattab@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/08 16:13:24 by wkhattab          #+#    #+#             */
/*   Updated: 2024/03/10 15:26:24 by wkhattab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# define WIDTH 800
# define LENGTH 800
# define ESC_KEY 53
# define RIGHT_ARROW 124
# define LEFT_ARROW 123
# define UP_ARROW 126
# define DOWN_ARROW 125
# define INCREASE_MAX_ITER 69
# define LOWER_MAX_ITER 88
# define NUMB3 85
# define NUMB0 82
# define NUMB1 83

# include "mlx.h"
# include <stdlib.h>
# include <unistd.h>

typedef struct s_img {
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}		t_img;

typedef struct s_fractal
{
	void	*mlx;
	void	*win;
	t_img	img;
	double	move_x;
	double	move_y;
	double	scale;
	double	max_x;
	double	min_x;
	double	max_y;
	double	min_y;
	int		max_iter;
	double	c_real;
	double	c_imag;
	char	*title;
	int		color;
	int		start_color;
	int		end_color;
}	t_fractal;

void	draw_m_pixel(t_fractal *fractal, int x, int y, double c_im);
void	draw_mandel(t_fractal *fractal);
void	draw_j_pixel(t_fractal *fractal, int x, int y, double z_im);
void	draw_julia(t_fractal *fractal);
int		close_window(t_fractal *fractal);
int		key_press(int keycode, t_fractal *fractal);
void	zoom_out(double x, double y, t_fractal *fractal);
void	zoom_in(double x, double y, t_fractal *fractal);
int		key_mouse(int keycode, int x, int y, t_fractal *fractal);
void	int_fractal(t_fractal *fractal);
int		check_arg(char *str);
void	hook_event(t_fractal *fractal);
void	my_mlx_pixel_put(t_img *data, int x, int y, int color);
void	ft_put_error(void);
int		ft_strlen(char *str);
int		if_same_word(char *s1, char *s2);
double	convert_coord(double x, double new_min_x, double new_max_x, 
			double old_max_x);
double	add_float(char *str, int i);
double	ft_atod(char *str);

#endif
