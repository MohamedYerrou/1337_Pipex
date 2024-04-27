/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: myerrou <myerrou@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/31 20:16:28 by myerrou           #+#    #+#             */
/*   Updated: 2024/08/24 00:59:36 by myerrou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	is_error(char **av)
{
	if (access(*av, F_OK) == -1)
	{
		write(1, "pipex: ", 7);
		perror(*av);
		exit(1);
	}
}

void	no_command(char **av)
{
	int	x;

	x = ft_strlen(*av);
	if (!ft_strncmp(*av, "", x) || !ft_strncmp(*av, " ", x))
	{
		write(1, "pipex: ", 7);
		ft_putstr_fd(*av, 1);
		ft_putstr_fd(": command not found\n", 1);
		exit(127);
	}
}

void	child2_process(char **av, char **env, t_pipex *pipex)
{
	pipex->pid2 = fork();
	if (pipex->pid2 == -1)
	{
		perror("forking failure");
		exit(1);
	}
	else if (pipex->pid2 == 0)
	{
		is_error(&av[4]);
		if (access(av[4], W_OK) == -1)
		{
			write(1, "pipex: ", 7);
			perror(av[4]);
			exit(1);
		}
		no_command(&av[3]);
		dup2(pipex->file2, STDOUT_FILENO);
		dup2(pipex->fd[0], STDIN_FILENO);
		close(pipex->fd[1]);
		close(pipex->file2);
		close(pipex->fd[0]);
		execute_cmd(av[3], env);
	}
}

void	child1_process(char **av, char **env, t_pipex *pipex)
{
	pipex->pid1 = fork();
	if (pipex->pid1 == -1)
	{
		perror("forking failure");
		exit(1);
	}
	else if (pipex->pid1 == 0)
	{
		is_error(&av[1]);
		if (access(av[1], R_OK) == -1)
		{
			write(1, "pipex: ", 7);
			perror(av[1]);
			exit(1);
		}
		no_command(&av[2]);
		dup2(pipex->file1, STDIN_FILENO);
		dup2(pipex->fd[1], STDOUT_FILENO);
		close(pipex->fd[0]);
		close(pipex->file1);
		close(pipex->fd[1]);
		execute_cmd(av[2], env);
	}
	else
		child2_process(av, env, pipex);
}

int	main(int ac, char **av, char **env)
{
	int		data;
	t_pipex	pipex;

	if (ac == 5)
	{
		pipex.file1 = open(av[1], O_RDONLY);
		pipex.file2 = open(av[4], O_CREAT | O_RDWR | O_TRUNC, 0777);
		if (pipe(pipex.fd) == -1)
		{
			perror("pipe failed");
			exit(1);
		}
		child1_process(av, env, &pipex);
		close(pipex.fd[0]);
		close(pipex.fd[1]);
		waitpid(pipex.pid1, &data, 0);
		waitpid(pipex.pid2, &data, 0);
		if (WIFEXITED(data))
			exit(WEXITSTATUS(data));
	}
	else
	{
		ft_putstr_fd("Error\nPlease put five arguments :", 1);
		ft_putstr_fd(" ./pipex <file1> <cmd1> <cmd2> <file2>\n", 1);
	}
}
