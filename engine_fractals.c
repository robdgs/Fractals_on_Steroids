/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine_fractals.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 15:09:01 by rd-agost          #+#    #+#             */
/*   Updated: 2026/01/26 15:16:38 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	ft_mandel_comp(double px, double py, t_fractal_engine *eng)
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

int	ft_julia_comp(double zr, double zi, t_fractal_engine *eng)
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

int	ft_engine_com(t_fractal_engine *eng, double x, double y)
{
	return (eng->ops->compute_point(x, y, eng));
}