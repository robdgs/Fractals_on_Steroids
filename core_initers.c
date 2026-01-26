/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   core_initers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 15:02:30 by rd-agost          #+#    #+#             */
/*   Updated: 2026/01/26 17:44:16 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	ft_app_init_defaults(t_app_state *app)
{
	ft_viewport_init(&app->viewport);
	ft_palette_init(&app->palette, 256);
	app->mouse_x = 0;
	app->mouse_y = 0;
	app->interactive_mode = 0;
	app->needs_redraw = 1;
}

void	ft_init_mlx(t_app_state *app)
{
	app->mlx = mlx_init();
	if (!app->mlx)
	{
		free(app);
		ft_error_exit("Failed to initialize MLX");
	}
}

void	ft_init_window(t_app_state *app)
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

void	ft_init_render_engine(t_app_state *app, char *fractal_type)
{
	app->buffer = ft_buf_create(app->mlx, WIN_WIDTH, WIN_HEIGHT);
	app->engine = ft_engine_create(fractal_type);
	if (!app->buffer || !app->engine)
	{
		ft_app_destroy(app);
		ft_error_exit("Failed to initialize render engine");
	}
}
