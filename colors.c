/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   colors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:17:35 by rd-agost          #+#    #+#             */
/*   Updated: 2026/01/26 17:40:56 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static int	interpol_color(int color1, int color2, double t)
{
	int	r[3];
	int	g[3];
	int	b[3];
	
	r[1] = (color1 >> 16) & 0xFF;
	g[1] = (color1 >> 8) & 0xFF;
	b[1] = color1 & 0xFF;
	r[2] = (color2 >> 16) & 0xFF;
	g[2] = (color2 >> 8) & 0xFF;
	b[2] = color2 & 0xFF;
	r[0] = r[1] + (int)((r[2] - r[1]) * t);
	g[0] = g[1] + (int)((g[2] - g[1]) * t);
	b[0] = b[1] + (int)((b[2] - b[1]) * t);
	return ((r[0] << 16) | (g[0] << 8) | b[0]);
}

void	ft_generate_palette(int *colors, int size)
{
	int		i;
	double	t;
	int		key_colors[5];

	key_colors[0] = 0x12001F;
	key_colors[1] = 0x5A00FF;
	key_colors[2] = 0xFF4DFF;
	key_colors[3] = 0xFF0088;
	key_colors[4] = 0x2A002F;
	i = 0;
	while (i < size)
	{
		t = (double)i / (double)(size - 1);
		t = t * 4.0;/* Map to 0-4 range for 5 key colors */
		if (t < 1.0)
			colors[i] = interpol_color(key_colors[0], key_colors[1], t);
		else if (t < 2.0)
			colors[i] = interpol_color(key_colors[1], key_colors[2], t - 1.0);
		else if (t < 3.0)
			colors[i] = interpol_color(key_colors[2], key_colors[3], t - 2.0);
		else
			colors[i] = interpol_color(key_colors[3], key_colors[4], t - 3.0);
		i++;
	}
}

int	ft_palette_get_color(t_color_palette *pal, int iter, int max_iter)
{
	int		index;
	double	t;

	if (iter >= max_iter)
		return (0x000000);
	t = (double)iter / (double)max_iter;
	t = sqrt(t);
	index = (int)(t * (pal->size - 1));
	index = (index + pal->shift_offset) % pal->size;
	return (pal->colors[index]);
}

void	ft_palette_shift(t_color_palette *pal, int amount)
{
	pal->shift_offset = (pal->shift_offset + amount) % pal->size;
	if (pal->shift_offset < 0)
		pal->shift_offset += pal->size;
}
