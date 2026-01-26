/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   core.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:15:49 by rd-agost          #+#    #+#             */
/*   Updated: 2026/01/26 17:44:34 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	ft_set_julia_params(t_app_state *app, char **params)
{
	double	real;
	double	imag;

	if (!params || !app->engine->ops->set_parameter)
		return ;
	ft_parse_double(params[0], &real);
	ft_parse_double(params[1], &imag);
	app->engine->ops->set_parameter(app->engine, real, imag);
}

t_app_state	*ft_app_create(char *fractal_type, char **params)
{
	t_app_state	*app;

	app = malloc(sizeof(t_app_state));
	if (!app)
		ft_error_exit("Memory allocation failed");
	ft_app_init_defaults(app);
	ft_init_mlx(app);
	ft_init_window(app);
	ft_init_render_engine(app, fractal_type);
	ft_set_julia_params(app, params);
	ft_events_register(app);
	return (app);
}

void	ft_app_destroy(t_app_state *app)
{
	if (!app)
		return ;
	if (app->buffer)
		ft_buf_destroy(app->mlx, app->buffer);
	if (app->engine)
		ft_engine_destroy(app->engine);
	if (app->palette.colors)
		ft_palette_destroy(&app->palette);
	if (app->win)
		mlx_destroy_window(app->mlx, app->win);
	if (app->mlx)
	{
		mlx_destroy_display(app->mlx);
		free(app->mlx);
	}
	free(app);
}

void	ft_app_run(t_app_state *app)
{
	ft_render_fractal(app);
	ft_buf_display(app->mlx, app->win, app->buffer);
	mlx_loop(app->mlx);
}
