/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_register.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/19 13:36:24 by rd-agost          #+#    #+#             */
/*   Updated: 2026/02/19 13:40:59 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	ft_events_register(t_app_state *app)
{
	mlx_hook(app->win, KeyPress, KeyPressMask,
		ft_event_key_press, app);
	mlx_hook(app->win, ButtonPress, ButtonPressMask,
		ft_event_m_press, app);
	mlx_hook(app->win, MotionNotify, PointerMotionMask,
		ft_event_m_move, app);
	mlx_hook(app->win, DestroyNotify, StructureNotifyMask,
		ft_event_close, app);
}
