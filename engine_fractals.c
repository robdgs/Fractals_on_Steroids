/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine_fractals.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 15:09:01 by rd-agost          #+#    #+#             */
/*   Updated: 2026/01/26 17:51:03 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	ft_mandel_comp(double px, double py, t_fractal_engine *eng)
{
	double	zr[2];
	double	zi[2];
	double	zr_tmp;
	int		iter;

	zr[0] = 0.0;
	zi[0] = 0.0;
	iter = 0;
	while (iter < eng->max_iterations)
	{
		zr[1] = zr[0] * zr[0];
		zi[1] = zi[0] * zi[0];
		if (zr[1] + zi[1] > ESCAPE_RADIUS * ESCAPE_RADIUS)
			return (iter);
		zr_tmp = zr[1] - zi[1] + px;
		zi[0] = 2.0 * zr[0] * zi[0] + py;
		zr[0] = zr_tmp;
		iter++;
	}
	return (iter);
}

int	ft_julia_comp(double zr, double zi, t_fractal_engine *eng)
{
	double	zr_tmp;
	double	zr2;
	double	zi2;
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
