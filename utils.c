/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:17:35 by rd-agost          #+#    #+#             */
/*   Updated: 2026/02/19 13:49:29 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	ft_putstr_fd(char *s, int fd)
{
	int	i;

	if (!s)
		return ;
	i = 0;
	while (s[i])
	{
		write(fd, &s[i], 1);
		i++;
	}
}

int	ft_strcmp(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

void	ft_error_exit(char *msg)
{
	ft_putstr_fd("\nError: ", 2);
	ft_putstr_fd(msg, 2);
	ft_putstr_fd("\n", 2);
	ft_print_usage();
	exit(EXIT_FAILURE);
}

int	ft_validate_julia_params(char **params)
{
	double	real;
	double	imag;

	if (!params || !params[0] || !params[1])
		return (0);
	if (!ft_parse_double(params[0], &real))
		ft_error_exit("Invalid real parameter");
	if (!ft_parse_double(params[1], &imag))
		ft_error_exit("Invalid imaginary parameter");
	return (1);
}
