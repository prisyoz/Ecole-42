/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:46:56 by pang              #+#    #+#             */
/*   Updated: 2026/12/01 19:46:56 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

// check if all digits
bool check_digits(std::string str)
{
	if (str.empty())
		return false ;
	return (str.find_first_not_of("0123456789") == std::string::npos);
}

int parse_argument(char **argv, std::vector<int> &arr, int argc)
{
	for (int i = 1; i < argc; i++)
	{
		if (!check_digits(argv[i]))
		{
			std::cerr << "Error: Digits only" << std::endl;
			return 0;
		}

		char *endptr;
		unsigned long val = std::strtoul(argv[i], &endptr, 10);
		if (val > INT_MAX)
		{
			std::cerr << "Error: Number overflow interger limits: " << argv[i] << std::endl;
			return 0;
		}
		arr.push_back(static_cast<int>(val));
	}
	return 1;
}

double getTime()
{
	struct timeval tv;
	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000000.0) + tv.tv_usec;
}
