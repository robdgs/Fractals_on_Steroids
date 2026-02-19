/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 15:25:32 by rd-agost          #+#    #+#             */
/*   Updated: 2026/02/19 14:12:53 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <math.h>
# include <X11/X.h>
# include <X11/keysym.h>
# include "minilibx-linux/mlx.h"

# define WIN_WIDTH 700
# define WIN_HEIGHT 700
# define MAX_ITER_DEFAULT 64
# define ESCAPE_RADIUS 2.0

/* palette */
typedef struct s_color_palette
{
	int		*colors;
	int		size;
	int		shift_offset;
}	t_color_palette;

/* point */
typedef struct s_point
{
	double	x;
	double	y;
}	t_point;

/* viewport*/
typedef struct s_viewport
{
	double	center_x;
	double	center_y;
	double	scale;
	double	aspect_ratio;
}	t_viewport;

/* fractal algorithm interface*/
typedef struct s_fractal_ops	t_fractal_ops;
typedef struct s_fractal_engine	t_fractal_engine;

struct s_fractal_ops
{
	int		(*compute_point)(double x, double y, t_fractal_engine *engine);
	void	(*set_parameter)(t_fractal_engine *engine, double x, double y);
	char	*name;
};

/* engine */
struct s_fractal_engine
{
	t_fractal_ops	*ops;
	int				max_iterations;
	double			param_real;
	double			param_imag;
	void			*custom_data;
};

/* render buffer */
typedef struct s_render_buffer
{
	void	*img_ptr;
	char	*data;
	int		bpp;
	int		line_size;
	int		endian;
	int		width;
	int		height;
	int		dirty;
}	t_render_buffer;

/* state management */
typedef struct s_app_state
{
	void				*mlx;
	void				*win;
	t_render_buffer		*buffer;
	t_fractal_engine	*engine;
	t_viewport			viewport;
	t_color_palette		palette;
	int					mouse_x;
	int					mouse_y;
	int					interactive_mode;
	int					needs_redraw;
}	t_app_state;

/* core*/
t_app_state			*ft_app_create(char *fractal_type, char **params);
void				ft_app_destroy(t_app_state *app);
void				ft_app_run(t_app_state *app);

/* core iniiters*/
void				ft_app_init_defaults(t_app_state *app);
void				ft_init_mlx(t_app_state *app);
void				ft_init_window(t_app_state *app);
void				ft_init_render_engine(t_app_state *app, char *fractal_type);

/* engine */
t_fractal_engine	*ft_engine_create(char *type);
void				ft_engine_destroy(t_fractal_engine *engine);

/* fractals computing  - engine_fractals	*/
int					ft_mandel_comp(double px, double py, t_fractal_engine *eng);
int					ft_julia_comp(double zr, double zi, t_fractal_engine *eng);
int					ft_engine_com(t_fractal_engine *eng, double x, double y);

/* fractal implementations - engine */
t_fractal_ops		*ft_get_mandelbrot_ops(void);
t_fractal_ops		*ft_get_julia_ops(void);

/* viewport*/
void				ft_viewport_init(t_viewport *vp);
void				ft_vport_zoom(t_viewport *vp, double factor, int x, int y);
void				ft_viewport_pan(t_viewport *vp, double dx, double dy);
void				ft_viewport_screen_to_world(t_viewport *vp, int sx, int sy,
						t_point *world);

/* rendering */
t_render_buffer		*ft_buf_create(void *mlx, int width, int height);
void				ft_buf_destroy(void *mlx, t_render_buffer *buf);
void				ft_buf_put_pixel(t_render_buffer *buf, int x, int y,
						int color);
void				ft_buf_display(void *mlx, void *win, t_render_buffer *buf);
void				ft_render_fractal(t_app_state *app);

/* colors */
void				ft_palette_init(t_color_palette *pal, int size);
void				ft_palette_destroy(t_color_palette *pal);
int					ft_palette_get_color(t_color_palette *pal, int iter,
						int max_iter);
void				ft_palette_shift(t_color_palette *pal, int amount);
void				ft_generate_palette(int *colors, int size);

/* events */
//typedef int	(*t_event_handler)(int code, void *data);
void				ft_events_register(t_app_state *app);
int					ft_event_key_press(int key, t_app_state *app);
int					ft_event_m_press(int btn, int x, int y, t_app_state *app);
int					ft_event_m_move(int x, int y, t_app_state *app);
int					ft_event_close(t_app_state *app);

/* utils */
int					ft_parse_double(char *str, double *out);
void				ft_error_exit(char *msg);
void				ft_print_usage(void);
int					ft_strcmp(const char *s1, const char *s2);
void				ft_putstr_fd(char *s, int fd);
int					ft_validate_julia_params(char **params);

/* parser */
int					ft_isspace(char c);
int					ft_isdigit(char c);
int					ft_validate_number_format(char *str);
double				ft_atof(char *str);

#endif