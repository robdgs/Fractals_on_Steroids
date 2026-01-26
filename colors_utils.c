/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   colors_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 14:58:32 by rd-agost          #+#    #+#             */
/*   Updated: 2026/01/26 17:31:03 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	ft_palette_init(t_color_palette *pal, int size)
{
	pal->colors = malloc(sizeof(int) * size);
	if (!pal->colors)
		return ;
	pal->size = size;
	pal->shift_offset = 0;
	ft_generate_palette(pal->colors, size);
}

void	ft_palette_destroy(t_color_palette *pal)
{
	if (pal->colors)
	{
		free(pal->colors);
		pal->colors = NULL;
	}
}
