/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_1.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 16:13:59 by rd-agost          #+#    #+#             */
/*   Updated: 2026/02/19 14:17:08 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static int	ft_check_chars(char *str, int *i, int *has_digit)
{
	int	has_dot;

	has_dot = 0;
	while (str[*i])
	{
		if (ft_isdigit(str[*i]))
			*has_digit = 1;
		else if (str[*i] == '.' && !has_dot)
			has_dot = 1;
		else if (!ft_isspace(str[*i]))
			return (0);
		else
			break ;
		(*i)++;
	}
	return (1);
}

int	ft_validate_number_format(char *str)
{
	int	i;
	int	has_digit;

	i = 0;
	has_digit = 0;
	while (ft_isspace(str[i]))
		i++;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!ft_check_chars(str, &i, &has_digit))
		return (0);
	while (ft_isspace(str[i]))
		i++;
	return (str[i] == '\0' && has_digit);
}

static double	ft_parse_fraction(char *str, int *i)
{
	double	result;
	double	fraction;

	result = 0.0;
	fraction = 0.1;
	if (str[*i] == '.')
	{
		(*i)++;
		while (ft_isdigit(str[*i]))
		{
			result += (str[*i] - '0') * fraction;
			fraction *= 0.1;
			(*i)++;
		}
	}
	return (result);
}

double	ft_atof(char *str)
{
	double	result;
	int		sign;
	int		i;

	result = 0.0;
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
	result += ft_parse_fraction(str, &i);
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
