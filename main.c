/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 15:26:24 by rd-agost          #+#    #+#             */
/*   Updated: 2026/02/19 13:50:01 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	ft_print_usage(void)
{
	write(1, "\nUsage: ./fractol <fractal_type> [parameters]\n\n", 48);
	write(1, "Fractal Types:\n", 16);
	write(1, "  mandelbrot               : No parameters\n", 43);
	write(1, "  julia <real> <imaginary> : Two parameters\n\n", 45);
	write(1, "Examples:\n", 10);
	write(1, "  ./fractol mandelbrot\n", 23);
	write(1, "  ./fractol julia -0.7 0.27015\n", 35);
}

void	error_exit(char *msg)
{
	ft_putstr_fd("\nError: ", 2);
	ft_putstr_fd(msg, 2);
	ft_putstr_fd("\n", 2);
	ft_print_usage();
	exit(EXIT_FAILURE);
}

static int	ft_validate_args(int ac, char **av)
{
	if (ac < 2)
		return (0);
	if (ft_strcmp(av[1], "mandelbrot") == 0 && ac == 2)
		return (1);
	if (ft_strcmp(av[1], "julia") == 0 && ac == 4)
	{
		ft_validate_julia_params(&av[2]);
		return (1);
	}
	return (0);
}

int	main(int ac, char **av)
{
	t_app_state	*app;

	if (!ft_validate_args(ac, av))
		error_exit("Invalid arguments");
	if (ac > 2)
		app = ft_app_create(av[1], &av[2]);
	else
		app = ft_app_create(av[1], NULL);
	if (!app)
		error_exit("Failed to initialize application");
	ft_app_run(app);
	return (0);
}
