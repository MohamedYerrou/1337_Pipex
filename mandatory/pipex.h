/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: myerrou <myerrou@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/31 20:16:32 by myerrou           #+#    #+#             */
/*   Updated: 2024/08/12 17:16:05 by myerrou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

typedef struct s_pipex
{
	pid_t			pid1;
	pid_t			pid2;
	int				fd[2];
	int				file1;
	int				file2;
}					t_pipex;

typedef struct s_make
{
	void			*data;
	struct s_make	*next;
}					t_make;

size_t				ft_strlen(const char *str);
size_t				ft_count(char const *s, char c);
t_make				*ft_lstlast(t_make *lst);
t_make				*ft_lstnew(void *data);
void				*ft_make(size_t size);
void				ft_putstr_fd(char *s, int fd);
void				ft_lstadd_back(t_make **lst, t_make *new);
void				ft_free(char **sub);
char				*ft_strjoin(char *s1, char *s2);
char				*ft_substr(const char *s, unsigned int start, size_t len);
char				**ft_split(char const *s, char c);
int					creat_string(char const *s, char c, char **sub, size_t len);
void				execute_cmd(char *av, char **env);
char				*find_path(char *av, char **env);
char				*check_buffer(char *av, char **buffer);
void				check_args_path(char *av, char *path);
char				*check_env_path(char **env);
void				is_error(char **av);
int					ft_strncmp(char *s1, char *s2, size_t n);
void				no_command(char **av);

#endif
