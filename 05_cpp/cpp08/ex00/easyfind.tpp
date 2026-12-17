/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   easyfind.tpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 21:12:09 by pang              #+#    #+#             */
/*   Updated: 2026/07/12 21:12:10 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EASYFIND_TPP
# define EASYFIND_TPP

#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>

// first occurence of the second parameter in the first parameter
// std::find first last value
template<typename T>
typename T::iterator easyfind(T& arr, int y)
{
    typename T::iterator it = std::find(arr.begin(), arr.end(), y);
    if (it == arr.end())
        throw std::runtime_error("Value not found");
    return it;
}

#endif