/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_buffer.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 17:17:00 by rd-agost          #+#    #+#             */
/*   Updated: 2026/01/26 17:18:24 by rd-agost         ###   ########.fr       */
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