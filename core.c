/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   core.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:15:49 by rd-agost          #+#    #+#             */
/*   Updated: 2026/01/17 17:18:49 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	ft_app_init_defaults(t_app_state *app)
{
	ft_viewport_init(&app->viewport);
	ft_palette_init(&app->palette, 256);
	app->mouse_x = 0;
	app->mouse_y = 0;
	app->interactive_mode = 0;
	app->needs_redraw = 1;
}

static void	ft_init_mlx(t_app_state *app)
{
	app->mlx = mlx_init();
	if (!app->mlx)
	{
		free(app);
		ft_error_exit("Failed to initialize MLX");
	}
}

static void	ft_init_window(t_app_state *app)
{
	app->win = mlx_new_window(app->mlx, WIN_WIDTH, WIN_HEIGHT,
			"Fract'ol v2 - Architecture");
	if (!app->win)
	{
		mlx_destroy_display(app->mlx);
		free(app->mlx);
		free(app);
		ft_error_exit("Failed to create window");
	}
}

static void	ft_init_render_engine(t_app_state *app, char *fractal_type)
{
	app->buffer = ft_buf_create(app->mlx, WIN_WIDTH, WIN_HEIGHT);
	app->engine = ft_engine_create(fractal_type);
	if (!app->buffer || !app->engine)
	{
		ft_app_destroy(app);
		ft_error_exit("Failed to initialize render engine");
	}
}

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
		mlx_destroint	ft_validate_julia_params(char **params)y_display(app->mlx);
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