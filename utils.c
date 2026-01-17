/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:17:35 by rd-agost          #+#    #+#             */
/*   Updated: 2026/01/17 17:08:07 by rd-agost         ###   ########.fr       */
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

static int	ft_isspace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || 
			c == '\v' || c == '\f' || c == '\r');
}

static int	ft_isdigit(char c)
{
	return (c >= '0' && c <= '9');
}

static int	ft_validate_number_format(char *str)
{
	int	i;
	int	has_digit;
	int	has_dot;

	i = 0;
	has_digit = 0;
	has_dot = 0;
	while (ft_isspace(str[i]))
		i++;
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (str[i])
	{
		if (ft_isdigit(str[i]))
			has_digit = 1;
		else if (str[i] == '.' && !has_dot)
			has_dot = 1;
		else if (!ft_isspace(str[i]))
			return (0);
		else
			break;
		i++;
	}
	while (ft_isspace(str[i]))
		i++;
	return (str[i] == '\0' && has_digit);
}

static double	ft_atof(char *str)
{
	double	result;
	double	fraction;
	int		sign;
	int		i;

	result = 0.0;
	fraction = 0.1;
	sign = 1;
	i = 0;
	
	while (ft_isspace(str[i]))
		i++;
	if (str[i] == '-')
		sign = -1;
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (ft_isdigit(str[i]))
		result = result * 10.0 + (str[i++] - '0');
	if (str[i] == '.')
	{
		i++;
		while (ft_isdigit(str[i]))
		{
			result += (str[i++] - '0') * fraction;
			fraction *= 0.1;
		}
	}
	return (result * sign);
}

int	ft_parse_double(char *str, double *out)
{
	double	value;

	if (!str || !out)
		return (0);
	if (!ft_validate_number_format(str))
	{
		ft_putstr_fd("Invalid number format: ", 2);
		ft_putstr_fd(str, 2);
		ft_putstr_fd("\n", 2);
		return (0);
	}
	value = ft_atof(str);
	if (value < -2.0 || value > 2.0)
	{
		ft_putstr_fd("Parameter out of range [-2, 2]: ", 2);
		ft_putstr_fd(str, 2);
		ft_putstr_fd("\n", 2);
		return (0);
	}
	*out = value;
	return (1);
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