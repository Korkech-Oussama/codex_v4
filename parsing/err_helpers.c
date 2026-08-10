/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   err_helpers.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okorkech <yourLogin@student.42.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 13:06:20 by okorkech          #+#    #+#             */
/*   Updated: 2026/07/21 13:21:57 by okorkech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	check_is_numeric(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	check_overflow(char *str)
{
	int	i;
	int	sign;
	int	len;

	i = 0;
	sign = 1;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] == '0')
		i++;
	len = strlen(&str[i]);
	if (len > 10)
		return (0);
	if (len < 10)
		return (1);
	if (sign == 1 && strcmp(&str[i], "2147483647") > 0)
		return (0);
	if (sign == -1 && strcmp(&str[i], "2147483648") > 0)
		return (0);
	return (1);
}
