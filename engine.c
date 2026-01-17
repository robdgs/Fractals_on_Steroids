/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:15:46 by rd-agost          #+#    #+#             */
/*   Updated: 2026/01/17 14:29:58 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static int	ft_mandelbrot_compute(double px, double py, t_fractal_engine *eng)
{
	double	zr, zi, zr_tmp;
	double	zr2, zi2;
	int		iter;

	zr = 0.0;
	zi = 0.0;
	iter = 0;
	while (iter < eng->max_iterations)
	{
		zr2 = zr * zr;
		zi2 = zi * zi;
		if (zr2 + zi2 > ESCAPE_RADIUS * ESCAPE_RADIUS)
			return (iter);
		zr_tmp = zr2 - zi2 + px;
		zi = 2.0 * zr * zi + py;
		zr = zr_tmp;
		iter++;
	}
	return (iter);
}

t_fractal_ops	*ft_get_mandelbrot_ops(void)
{
	static t_fractal_ops	ops = {
		.compute_point = ft_mandelbrot_compute,
		.set_parameter = NULL,
		.name = "Mandelbrot"
	};
	return (&ops);
}

static void	julia_set_param(t_fractal_engine *eng, double real, double imag)
{
	eng->param_real = real;
	eng->param_imag = imag;
}

static int	julia_compute(double zr, double zi, t_fractal_engine *eng)
{
	double	zr_tmp, zr2, zi2;
	int		iter;

	iter = 0;
	while (iter < eng->max_iterations)
	{
		zr2 = zr * zr;
		zi2 = zi * zi;
		
		if (zr2 + zi2 > ESCAPE_RADIUS * ESCAPE_RADIUS)
			return (iter);
		zr_tmp = zr2 - zi2 + eng->param_real;
		zi = 2.0 * zr * zi + eng->param_imag;
		zr = zr_tmp;
		
		iter++;
	}
	return (iter);
}

t_fractal_ops	*ft_get_julia_ops(void)
{
	static t_fractal_ops	ops = {
		.compute_point = julia_compute,
		.set_parameter = julia_set_param,
		.name = "Julia"
	};
	return (&ops);
}

t_fractal_engine	*ft_engine_create(char *type)
{
	t_fractal_engine	*eng;

	eng = malloc(sizeof(t_fractal_engine));
	if (!eng)
		return (NULL);
	if (ft_strcmp(type, "mandelbrot") == 0)
		eng->ops = ft_get_mandelbrot_ops();
	else if (ft_strcmp(type, "julia") == 0)
		eng->ops = ft_get_julia_ops();
	else
	{
		free(eng);
		return (NULL);
	}
	eng->max_iterations = MAX_ITER_DEFAULT;
	eng->param_real = -0.7;
	eng->param_imag = 0.27015;
	eng->custom_data = NULL;
	return (eng);
}

void	ft_engine_destroy(t_fractal_engine *engine)
{
	if (engine)
		free(engine);
}

int	ft_engine_com(t_fractal_engine *eng, double x, double y)
{
	return (eng->ops->compute_point(x, y, eng));
}