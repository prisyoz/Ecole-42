/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 21:12:36 by pang              #+#    #+#             */
/*   Updated: 2026/07/12 21:12:36 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Span.hpp"

Span::Span() : arr(), size(0) {}

Span::Span(unsigned int N) : arr(), size(N) {}

Span::Span(const Span& src) : arr(src.arr), size(src.size) {}

Span& Span::operator=(const Span& src)
{
    if (this != &src)
    {
        size = src.size;
		arr = src.arr;
    }
    return *this;
}

Span::~Span() {}

void Span::addNumber(int n)
{
	if (arr.size() >= size)
		throw std::length_error("Array is full");
	arr.push_back(n);
}

void Span::addNumber(std::vector<int>::iterator begin, std::vector<int>::iterator end)
{
    if (arr.size() + std::distance(begin, end) > size)
        throw std::length_error("Array is full");
    arr.insert(arr.end(), begin, end);
}

int Span::shortestSpan() const
{
    if (arr.size() < 2)
        throw std::logic_error("Not enough elements");

    std::vector<int> sorted = arr;
    std::sort(sorted.begin(), sorted.end());
    int min_diff = sorted[1] - sorted[0];

    for (size_t i = 0; i < sorted.size() - 1; i++)
    {
        int diff = sorted[i + 1] - sorted[i];
        if (diff < min_diff)
            min_diff = diff;
    }
    return min_diff;
}

int Span::longestSpan() const
{
    if (arr.size() < 2)
        throw std::logic_error("Not enough elements");

    std::vector<int> sorted = arr;
    std::sort(sorted.begin(), sorted.end());
    int max_diff = sorted[(sorted.size() - 1)] - sorted[0];

	return max_diff;
}

int Span::operator[](unsigned int index) const
{
	return index;
}