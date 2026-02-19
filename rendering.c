/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:16:32 by rd-agost          #+#    #+#             */
/*   Updated: 2026/02/19 13:54:41 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	ft_render_pixel(t_app_state *app, int x, int y)
{
	t_point	world;
	int		iterations;
	int		color;

	ft_viewport_screen_to_world(&app->viewport, x, y, &world);
	iterations = ft_engine_com(app->engine, world.x, world.y);
	color = ft_palette_get_color(&app->palette, iterations,
			app->engine->max_iterations);
	ft_buf_put_pixel(app->buffer, x, y, color);
}

void	ft_render_fractal(t_app_state *app)
{
	int	x;
	int	y;

	y = 0;
	while (y < WIN_HEIGHT)
	{
		x = 0;
		while (x < WIN_WIDTH)
		{
			ft_render_pixel(app, x, y);
			x++;
		}
		y++;
	}
	app->buffer->dirty = 1;
	app->needs_redraw = 0;
}
