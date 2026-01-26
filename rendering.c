/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:16:32 by rd-agost          #+#    #+#             */
/*   Updated: 2026/01/16 16:59:29 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

t_render_buffer	*ft_buf_create(void *mlx, int width, int height)
{
	t_render_buffer	*buf;

	buf = malloc(sizeof(t_render_buffer));
	if (!buf)
		return (NULL);
	
	buf->img_ptr = mlx_new_image(mlx, width, height);
	if (!buf->img_ptr)
	{
		free(buf);
		return (NULL);
	}
	
	buf->data = mlx_get_data_addr(buf->img_ptr, &buf->bpp, 
		&buf->line_size, &buf->endian);
	buf->width = width;
	buf->height = height;
	buf->dirty = 1;
	
	return (buf);
}

void	ft_buf_destroy(void *mlx, t_render_buffer *buf)
{
	if (buf)
	{
		if (buf->img_ptr)
			mlx_destroy_image(mlx, buf->img_ptr);
		free(buf);
	}
}

void	ft_buf_put_pixel(t_render_buffer *buf, int x, int y, int color)
{
	char	*pixel;
	int		offset;

	if (x < 0 || x >= buf->width || y < 0 || y >= buf->height)
		return;
	
	offset = y * buf->line_size + x * (buf->bpp / 8);
	pixel = buf->data + offset;
	*(unsigned int *)pixel = color;
}

void	ft_buf_display(void *mlx, void *win, t_render_buffer *buf)
{
	if (buf->dirty)
	{
		mlx_put_image_to_window(mlx, win, buf->img_ptr, 0, 0);
		buf->dirty = 0;
	}
}

static void	ft_render_pixel(t_app_state *app, int x, int y)
{
	double	world_x, world_y;
	int		iterations;
	int		color;

	ft_viewport_screen_to_world(&app->viewport, x, y, &world_x, &world_y);
	iterations = ft_engine_com(app->engine, world_x, world_y);
	color = ft_palette_get_color(&app->palette, iterations, 
		app->engine->max_iterations);
	ft_buf_put_pixel(app->buffer, x, y, color);
}

void	ft_render_fractal(t_app_state *app)
{
	int	x, y;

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