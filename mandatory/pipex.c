/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: myerrou <myerrou@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/31 20:15:23 by myerrou           #+#    #+#             */
/*   Updated: 2024/08/12 16:53:56 by myerrou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*check_env_path(char **env)
{
	int		i;
	char	*path;

	i = 0;
	path = NULL;
	while (env[i])
	{
		if (!ft_strncmp(env[i], "PATH=", 5))
		{
			path = ft_substr(env[i], 5, ft_strlen(env[i]));
			break ;
		}
		i++;
	}
	return (path);
}

void	check_args_path(char *av, char *path)
{
	if (!path)
	{
		free(path);
		write(2, "pipex: ", 7);
		ft_putstr_fd(av, 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		exit(127);
	}
	if (!ft_strncmp(av, "/", 1) || !ft_strncmp(av, ".", 1))
	{
		write(2, "pipex: ", 7);
		ft_putstr_fd(av, 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		exit(1);
	}
}

char	*check_buffer(char *av, char **buffer)
{
	char	*exec;
	char	*cmd;
	int		i;

	i = 0;
	cmd = ft_strjoin("/", av);
	while (buffer[i] != NULL)
	{
		exec = ft_strjoin(buffer[i], cmd);
		if (access(exec, X_OK) == 0)
			break ;
		free(exec);
		i++;
	}
	if (buffer[i] == NULL && access(exec, X_OK) == -1)
	{
		ft_free(buffer);
		write(2, "pipex: ", 7);
		ft_putstr_fd(av, 2);
		ft_putstr_fd(": command not found\n", 2);
		exit(127);
	}
	return (exec);
}

char	*find_path(char *av, char **env)
{
	char	*path;
	char	**buffer;
	char	*exec;

	if (access(av, X_OK) == 0)
		return (av);
	path = check_env_path(env);
	check_args_path(av, path);
	buffer = ft_split(path, ':');
	free(path);
	exec = check_buffer(av, buffer);
	return (exec);
}

void	execute_cmd(char *av, char **env)
{
	char	**ag;
	char	*path;
	int		i;

	i = 0;
	while (av[i])
	{
		if (av[i] == ' ' || av[i] == '\t')
			av[i] = ' ';
		i++;
	}
	ag = ft_split(av, ' ');
	path = find_path(ag[0], env);
	if (!path)
		ft_free(ag);
	execve(path, ag, env);
	perror("execve failure");
}
