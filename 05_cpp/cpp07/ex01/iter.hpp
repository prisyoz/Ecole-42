/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   iter.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/03 23:42:19 by pang              #+#    #+#             */
/*   Updated: 2026/07/03 23:42:20 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ITER_HPP
# define ITER_HPP

#include <iostream>
#include <string>

// 1. address of array
// 2. length of array
// 3. function called

template<typename ptr, typename F>
void iter(ptr *x, size_t y, F z)
{
	for (size_t i = 0; i < y; i++)
		z(x[i]);
}

// functions template
template<typename data>
void add(data &x)
{
	x += 1.2;
}

template<typename str>
void print(const str& x)
{
	std::cout << x << " ";
}

void printSquare(double x)
{
	std::cout << (x * x) << " ";
}

#endif