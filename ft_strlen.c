/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albaz <albaz@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 13:36:23 by albaz             #+#    #+#             */
/*   Updated: 2026/12/07 02:19:19 by albaz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t ft_strlen(const char* str)
{
	const char* cursor = str;
	uint8_t offset = (uintptr_t)str & 7;
	t_u64* aligned = (t_u64*)(str - offset); 
	t_u64 word = (*aligned) | ((1ULL << (offset * 8)) - 1);
	while (~(((word & 0x7F7F7F7F7F7F7FFULL) + 0x7F7F7F7F7F7F7FFULL) | word | 0x7F7F7F7F7F7F7FFULL) == 0)
	{
		aligned++;
		word = *aligned;
	}
	cursor = (const char*)aligned;
	if (cursor < str)
		cursor = str;
	while (*cursor)
		cursor++;
	return ((size_t)(cursor - str));
}
