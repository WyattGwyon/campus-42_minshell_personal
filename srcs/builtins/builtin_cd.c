/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:37:56 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/16 18:08:09 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	calc_argc(char	**args);
static int	cd_try_directory(char	*dir);
static int	check_directory_perm_access(char	*dir);

int	builtin_cd(t_mini_data	*data, char	**args)
{
	t_env	*home;
	int		argc;

	argc = calc_argc(args);
	if (argc > 2)
		return (ft_dprintf(2, "minishell: cd: too many arguments"), 1);
	else if (argc == 1)
	{
		home = get_env_var(data->env, "HOME");
		if (!home)
		{
			ft_dprintf(2, "minishell: cd: HOME not set\n");
			return (1);
		}
		if (cd_try_directory(home->value) != 0)
			return (1);
	}
	else
	{
		if (args[1][0])
			if (cd_try_directory(args[1]))
				return (1);
	}
	refresh_pwd(data);
	return (0);
}

void	refresh_pwd(t_mini_data	*data)
{
	set_env_var(data, "OLDPWD", data->cwd, SH_VAR);
	free(data->cwd);
	data->cwd = getcwd(NULL, 0);
	if (!data->cwd)
	{
		data->cwd = safe_strdup(data, "/");
		ft_dprintf(2, "minishell: warning: getcwd fail, "
			"using root as cwd\n");
	}
	set_env_var(data, "PWD", data->cwd, SH_VAR);
}

static int	calc_argc(char	**args)
{
	int	argc;

	argc = 0;
	while (args[argc])
		argc++;
	return (argc);
}

static	int	cd_try_directory(char	*dir)
{
	if (check_directory_perm_access(dir) == 0)
	{
		if (chdir(dir) == -1)
		{
			ft_dprintf(2, "minishell: cd: %s: "
				"chdir failed\n", dir);
			return (1);
		}
	}
	else
		return (1);
	return (0);
}

static int	check_directory_perm_access(char	*dir)
{
	struct stat	path_stat;

	if (stat(dir, &path_stat) == -1)
	{
		if (errno == ENOENT)
			return (ft_dprintf(2, "minishell: cd: %s: "
				"No such file or directory\n", dir), 1);
		else
			return (ft_dprintf(2, "minishell: cd: %s: "
				"Permission denied\n", dir), 1);
	}
	if (!S_ISDIR(path_stat.st_mode))
		return (ft_dprintf(2, "minishell: cd: %s: "
				"Not a directory\n", dir), 1);
	if ((path_stat.st_mode & (S_IRUSR | S_IXUSR)) != (S_IRUSR | S_IXUSR))
		return (ft_dprintf(2, "minishell: cd: %s: "
				"Permission denied\n", dir), 1);
	return (0);
}
