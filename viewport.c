/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   viewport.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:16:29 by rd-agost          #+#    #+#             */
/*   Updated: 2026/01/17 14:34:42 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/*                                                                            */
/*   viewport.c - Viewport and Camera Management                            */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	ft_viewport_init(t_viewport *vp)
{
	vp->center_x = 0.0;
	vp->center_y = 0.0;
	vp->scale = 4.0;
	vp->aspect_ratio = (double)WIN_WIDTH / (double)WIN_HEIGHT;
}

void	ft_vport_zoom(t_viewport *vp, double factor, int mouse_x, int mouse_y)
{
	double	world_x, world_y;
	double	old_scale;
	
	/* mouse position to world coordinates before zoom */
	world_x = vp->center_x + (mouse_x - WIN_WIDTH / 2.0) 
		* (vp->scale / WIN_WIDTH);
	world_y = vp->center_y + (mouse_y - WIN_HEIGHT / 2.0) 
		* (vp->scale / WIN_HEIGHT);
	old_scale = vp->scale;
	vp->scale *= factor;
	/* Adjust center to keep mouse position fixed in world space */
	vp->center_x = world_x - (mouse_x - WIN_WIDTH / 2.0) 
		* (vp->scale / WIN_WIDTH);
	vp->center_y = world_y - (mouse_y - WIN_HEIGHT / 2.0) 
		* (vp->scale / WIN_HEIGHT);
}

void	ft_viewport_pan(t_viewport *vp, double dx, double dy)
{
	vp->center_x += dx * vp->scale;
	vp->center_y += dy * vp->scale;
}

void	ft_viewport_screen_to_world(t_viewport *vp, int screen_x, int screen_y,
		double *world_x, double *world_y)
{
	*world_x = vp->center_x + (screen_x - WIN_WIDTH / 2.0) 
		* (vp->scale / WIN_WIDTH);
	*world_y = vp->center_y + (screen_y - WIN_HEIGHT / 2.0) 
		* (vp->scale / WIN_HEIGHT);
}