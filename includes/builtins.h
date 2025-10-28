/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 23:35:01 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/28 23:59:36 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# define ERR_CD_ARGS_N "minishell: cd: too many arguments\n"
# define ERR_CD_NO_HOME "minishell: cd: HOME not set\n"
# define ERR_CD_GETCWD_FAIL "minishell: cd: chdir error! falling back to /tmp\n"
# define ERR_CD_CHDIR_FAIL "minishell: cd: %s: chdir failed\n"
# define ERR_CD_NOT_EXIST "minishell: cd: %s: No such file or directory\n"
# define ERR_CD_NO_PERM "minishell: cd: %s: Permission denied\n"
# define ERR_CD_NOT_A_DIR "minishell: cd: %s: Not a directory\n"
# define ERR_EXIT_ARGS_N "minishell: exit: too many arguments\n"
# define ERR_EXIT_INV_ARG "minishell: exit: %s: numeric argument required\n"
# define ERR_ENV_ARGS_N "minishell: env: too many arguments\n"
# define ERR_EXPORT_SYNTAX "minishell: export: `%s': not a valid identifier\n"
# define ERR_PWD_MISSING "minishell: pwd: something broke... cwd is gone.\n"

typedef struct s_minishell_data	t_mini_data;

int			builtin_exit(t_mini_data *data, char **args);
int			builtin_cd(t_mini_data *data, char **args);
int			builtin_env(t_mini_data *data, char **args);
int			builtin_pwd(t_mini_data *data, char **args);
int			builtin_unset(t_mini_data *data, char **args);
int			builtin_echo(t_mini_data *data, char **args);
int			builtin_export(t_mini_data *data, char **args);
int			builtin_null_cmd(t_mini_data *data, char **args);
void		print_sorted_env(t_mini_data	*data);
int			check_export_syntax(const char	*str);
char		*parse_env_var_name(t_mini_data	*data, const char	*str);
char		*parse_env_var_value(t_mini_data	*data, const char	*str);

#endif