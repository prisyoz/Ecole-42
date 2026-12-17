/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Array.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/04 00:04:44 by pang              #+#    #+#             */
/*   Updated: 2026/07/15 15:54:19 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_HPP
# define ARRAY_HPP

#include <iostream>

template<typename T> 
class Array
{
	private:
		T				*_array;
		unsigned int	_size;

	public:
		Array() : _array(NULL), _size(0) {}

		Array(unsigned int n) : _array(new T[n]()), _size(n) {}

		Array(const Array& src) : _array(NULL), _size(0)
		{
			*this = src;
		}
		
		Array& operator=(const Array& src)
		{
			if (this != &src)
			{
				delete [] _array;
				_size = src._size;
				_array = new T[_size]();
				for (unsigned int i = 0; i < _size; i++)
					_array[i] = src._array[i];
			}
			return *this;
		}

		~Array()
		{
			delete [] _array;
		}

		T& operator[](unsigned int index)
		{
			if (index >= _size)
				throw OutOfBoundsException();
			return _array[index];
		}

		const T& operator[](unsigned int index) const
		{
			if (index >= _size)
				throw OutOfBoundsException();
			return _array[index];
		}
		
		int size() const
		{
			return _size;
		}

		class OutOfBoundsException : public std::exception
		{
			public:
				virtual const char* what() const throw()
				{
					return "Index out of bounds";
				}
		};
};

template<typename T>
std::ostream& operator<<(std::ostream& os, const Array<T>& a)
{
	for (int i = 0; i < a.size(); i++)
		os << a[i];
	return os;
}

#endif