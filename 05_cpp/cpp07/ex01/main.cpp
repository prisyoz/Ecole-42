/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/03 23:42:24 by pang              #+#    #+#             */
/*   Updated: 2026/07/12 14:21:46 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "iter.hpp"

int main(void)
{
	{
		std::cout << "=== Integer array test ===\n";

		int A[] = {1, 2, 3, 4, 5};
		size_t len = sizeof(A) / sizeof(A[0]);

		std::cout << "Before: ";
		::iter(A, len, print<int>);

		std::cout << "\nAfter: ";
		::iter(A, len, add<int>);
		::iter(A, len, print<int>);
		std::cout << std::endl;
	}
	{
		std::cout << "\n=== Const array test ===\n";

		const std::string B[] = {"hello", "it's", "great", "mix"};
		size_t len = sizeof(B) / sizeof(B[0]);

		::iter(B, len, print<std::string>);
		std::cout << std::endl;

		std::cout << "\nchar test\n";
		char chars[] = {'a', 'b', 'c'};
		::iter(chars, 3, print<char>);
		std::cout << std::endl;
	}

	{
		std::cout << "\n=== Double array test ===\n";

		double C[] = {5.5, 7.5, 45.0, 25.9};
		size_t len = sizeof(C) / sizeof(C[0]);

		std::cout << "Before: ";
		::iter(C, len, print<double>);

		std::cout << "\nAfter: ";
		::iter(C, len, add<double>);
		::iter(C, len, print<double>);
		std::cout << std::endl;
	}

	{
		std::cout << "\n=== Regular Function ===\n";
		int E[] = {2, 4, 6};
		size_t len = sizeof(E) / sizeof(E[0]);

		::iter(E, len, printSquare);
		std::cout << std::endl;

		double F[] = {2.8, 4.9, 12.4};
		size_t elen = sizeof(F) / sizeof(F[0]);

		::iter(F, elen, printSquare);
		std::cout << std::endl;
	}
}
