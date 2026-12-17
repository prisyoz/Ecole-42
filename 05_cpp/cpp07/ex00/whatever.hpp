/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   whatever.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/03 23:42:37 by pang              #+#    #+#             */
/*   Updated: 2026/07/03 23:42:39 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WHATEVER_HPP
# define WHATEVER_HPP

#include <iostream>

template <typename data> 
void swap(data &x, data &y)
{
	data temp = x;
	x = y;
	y = temp;
}

template <typename data>
data min(data x, data y)
{
	if (x == y)
		return y;
	else if (x < y)
		return x;
	else
		return y;
}

template <typename data>
data max(data x, data y)
{
	if (x == y)
		return y;
	else if (x < y)
		return y;
	else
		return x;
}

#endif