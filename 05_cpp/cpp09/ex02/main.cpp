/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 15:53:37 by pang              #+#    #+#             */
/*   Updated: 2026/12/01 19:47:32 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

int main(int argc, char **argv)
{
	std::vector<int> vec;

	if (argc == 1)
	{
		std::cerr << "Error: arguments needed" << std::endl;
		return 1;
	}

	if (!parse_argument(argv, vec, argc))
		return 1;

	std::deque<int>  deq(vec.begin(), vec.end());

	printTruncated("Before: ", vec);

	double vec_start = getTime();
	fordJohnson(vec);
	double vec_end = getTime();
	double vec_time = vec_end - vec_start;

	printTruncated("After:  ", vec);

	std::cout << std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << vec.size() << " elements with std::vector : " << vec_time << " us" << std::endl;

	double deq_start = getTime();
	fordJohnson(deq);
	double deq_end = getTime();
	double deq_time = deq_end - deq_start;

	std::cout << "Time to process a range of " << deq.size() << " elements with std::deque : " << deq_time << " us" << std::endl;
	return 0;
}