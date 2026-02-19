/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:16:55 by rd-agost          #+#    #+#             */
/*   Updated: 2026/02/19 13:54:44 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	ft_event_close(t_app_state *app)
{
	ft_app_destroy(app);
	exit(EXIT_SUCCESS);
	return (0);
}

static int	ft_handle_special_keys(int key, t_app_state *app)
{
	if (key == XK_plus || key == XK_equal)
		app->engine->max_iterations += 10;
	else if (key == XK_minus)
	{
		app->engine->max_iterations -= 10;
		if (app->engine->max_iterations < 10)
			app->engine->max_iterations = 10;
	}
	else if (key == XK_c || key == XK_C)
		ft_palette_shift(&app->palette, 10);
	else if (key == XK_r || key == XK_R)
	{
		ft_viewport_init(&app->viewport);
		app->engine->max_iterations = MAX_ITER_DEFAULT;
	}
	else
		return (0);
	return (1);
}

int	ft_event_key_press(int key, t_app_state *app)
{
	if (key == XK_Escape)
		ft_event_close(app);
	else if (key == XK_Left)
		ft_viewport_pan(&app->viewport, -0.1, 0.0);
	else if (key == XK_Right)
		ft_viewport_pan(&app->viewport, 0.1, 0.0);
	else if (key == XK_Up)
		ft_viewport_pan(&app->viewport, 0.0, -0.1);
	else if (key == XK_Down)
		ft_viewport_pan(&app->viewport, 0.0, 0.1);
	else if (!ft_handle_special_keys(key, app))
		return (0);
	ft_render_fractal(app);
	ft_buf_display(app->mlx, app->win, app->buffer);
	return (0);
}

int	ft_event_m_press(int button, int x, int y, t_app_state *app)
{
	t_point	world;

	if (button == 4)
		ft_vport_zoom(&app->viewport, 0.9, x, y);
	else if (button == 5)
		ft_vport_zoom(&app->viewport, 1.1, x, y);
	else if (button == 1)
	{
		ft_viewport_screen_to_world(&app->viewport, x, y, &world);
		app->viewport.center_x = world.x;
		app->viewport.center_y = world.y;
	}
	else
		return (0);
	ft_render_fractal(app);
	ft_buf_display(app->mlx, app->win, app->buffer);
	return (0);
}

int	ft_event_m_move(int x, int y, t_app_state *app)
{
	t_point	world;

	app->mouse_x = x;
	app->mouse_y = y;
	if (app->interactive_mode && app->engine->ops->set_parameter)
	{
		ft_viewport_screen_to_world(&app->viewport, x, y, &world);
		app->engine->ops->set_parameter(app->engine, world.x, world.y);
		ft_render_fractal(app);
		ft_buf_display(app->mlx, app->win, app->buffer);
	}
	return (0);
}
