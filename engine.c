/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:15:46 by rd-agost          #+#    #+#             */
/*   Updated: 2026/01/26 15:36:45 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

t_fractal_ops	*ft_get_mandelbrot_ops(void)
{
	static t_fractal_ops	ops;

	ops.compute_point = ft_mandelbrot_compute;
	ops.set_parameter = NULL;
	ops.name = "Mandelbrot";
	return (&ops);
}

static void	julia_set_param(t_fractal_engine *eng, double real, double imag)
{
	eng->param_real = real;
	eng->param_imag = imag;
}

t_fractal_ops	*ft_get_julia_ops(void)
{
	static t_fractal_ops	ops;

	ops.compute_point = julia_compute;
	ops.set_parameter = julia_set_param;
	ops.name = "Julia";
	return (&ops)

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
