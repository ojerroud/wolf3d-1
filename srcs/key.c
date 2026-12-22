/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ojerroud <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/03/22 16:45:40 by ojerroud          #+#    #+#             */
/*   Updated: 2018/03/22 16:45:41 by ojerroud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "wolf.h"

static double	now(void)
{
	struct timespec	ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (ts.tv_sec + ts.tv_nsec / 1e9);
}

static void		update_speed(t_env *e)
{
	double	t;
	double	dt;

	t = now();
	dt = t - e->last_time;
	if (dt < FRAME_TIME)
	{
		usleep((FRAME_TIME - dt) * 1e6);
		t = now();
		dt = t - e->last_time;
	}
	if (e->last_time == 0 || dt > MAX_DT)
		dt = MAX_DT;
	e->last_time = t;
	e->player.speed_move = MOVE_SPEED * dt;
	e->player.speed_turn = TURN_SPEED * dt;
}

int		loop_hook(void *param)
{
	t_env	*e;

	e = param;
	update_speed(e);
	if (e->player.move_up)
		move_up(e);
	if (e->player.move_down)
		move_down(e);
	if (e->player.move_right)
		move_right(e);
	if (e->player.move_left)
		move_left(e);
	raycasting(e);
	mlx_put_image_to_window(e->mlx.mlx, e->mlx.win, e->mlx.img, 0, 0);
	// mlx_put_image_to_window(e->mlx.mlx, e->mlx.win, e->test, 0, 0);
	return (0);
}

int		red_cross(void *param)
{
	(void)param;
	exit(0);
}

void	key_move(int k, t_env *e)
{
	if (k == KEY_UP)
		e->player.move_up = !e->player.move_up;
	if (k == KEY_DOWN)
		e->player.move_down = !e->player.move_down;
	if (k == KEY_LEFT)
		e->player.move_left = !e->player.move_left;
	if (k == KEY_RIGHT)
		e->player.move_right = !e->player.move_right;
	if (k == KEY_ESC)
	{
		mlx_destroy_window(e->mlx.mlx, e->mlx.win);
		exit(0);
	}
}

int		key_press(int k, void *param)
{
	key_move(k, param);
	return (0);
}

int		key_hook(int k, void *param)
{
	key_move(k, param);
	return (0);
}
