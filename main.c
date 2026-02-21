/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 17:57:00 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/01 09:08:57 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	protect_helper(void)
{
	gc_free_all();
	exit(*get_exit_status());
}

void	shell_loop(t_env **env)
{
	char			*input;
	t_cmd			*cmd;
	struct termios	tmp_terminal;

	tcgetattr(STDIN_FILENO, &tmp_terminal);
	while (1)
	{
		input = readline("Shell > ");
		if (!input)
			protect_helper();
		if (!check_line(&input))
			continue ;
		add_history(input);
		cmd = parse(input, env);
		if (!cmd && *get_exit_status() != 44)
			set_exit_status(258);
		else if (!cmd && *get_exit_status() == 44)
			set_exit_status(0);
		if (cmd)
			ft_execute(cmd, env);
		gc_free_all1();
		tcsetattr(STDIN_FILENO, TCSANOW, &tmp_terminal);
	}
}

int	main(int ac, char **av, char **origin_env)
{
	t_env	*env_cpy;

	env_cpy = ft_env(origin_env);
	signal_handler();
	g_var = 0;
	(void)av;
	if (ac == 1)
		shell_loop(&env_cpy);
	gc_free_all();
}
