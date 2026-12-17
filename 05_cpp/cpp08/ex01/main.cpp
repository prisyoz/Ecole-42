/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 21:12:25 by pang              #+#    #+#             */
/*   Updated: 2026/10/12 23:10:10 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Span.hpp"

int main() 
{ 
	{
		std::cout << "=== Subject Test ===\n";
		Span sp = Span(5); 
		
		sp.addNumber(6); 
		sp.addNumber(3); 
		sp.addNumber(17); 
		sp.addNumber(9); 
		sp.addNumber(11); 
		
		std::cout << sp.shortestSpan() << std::endl; 
		std::cout << sp.longestSpan() << std::endl; 
	}

	{
		std::cout << "\n=== Full Array ===\n";
		Span sp(3);
		sp.addNumber(1);
		sp.addNumber(2);
		sp.addNumber(3);
		try
		{
			sp.addNumber(4);
			std::cout << "Number added" << std::endl;
		}
		catch(const std::exception& e)
		{
			std::cerr << e.what() << '\n';
		}
	}

	{
		std::cout << "\n=== Not enough elements ===\n";
		Span sp2(1);
		sp2.addNumber(43);
		try
		{
			std::cout << sp2.shortestSpan() << std::endl;
		}
		catch(const std::exception& e)
		{
			std::cerr << "shortest span: " << e.what() << '\n';
		}

		try
		{
			std::cout << sp2.longestSpan() << std::endl;
		}
		catch(const std::exception& e)
		{
			std::cerr << "longest span: " <<  e.what() << '\n';
		}
	}

	{
		std::cout << "\n=== Empty span ===\n";
		Span sp3(5);
		try
		{
			std::cout << sp3.shortestSpan() << std::endl;
		}
		catch(const std::exception& e)
		{
			std::cerr << "shortest span: " << e.what() << '\n';
		}

		try
		{
			std::cout << sp3.longestSpan() << std::endl;
		}
		catch(const std::exception& e)
		{
			std::cerr << "longest span: " << e.what() << '\n';
		}
	}
	
	{
		// testing of addNumber iterator also
		std::cout << "\n=== 1000 range test ===\n";
		srand(time(NULL));

		int total_number = 1000;
		Span sp(total_number);
		std::vector<int> num;
		
		for (int i = 0; i < total_number; i++)
			num.push_back(rand());

		sp.addNumber(num.begin(), num.end());

		std::cout << "Success: " << total_number << std::endl;
		std::cout << sp.shortestSpan() << std::endl; 
		std::cout << sp.longestSpan() << std::endl; 
	}

	{
		std::cout << "\n=== 10000 range test ===\n";
		srand(time(NULL));

		int total_number = 10000;
		Span sp(total_number);
		std::vector<int> num;
		
		for (int i = 0; i < total_number; i++)
			num.push_back(rand());

		sp.addNumber(num.begin(), num.end());

		std::cout << "Success: " << total_number << std::endl;
		std::cout << sp.shortestSpan() << std::endl; 
		std::cout << sp.longestSpan() << std::endl; 

	}
	return 0; 
}


// int minVal = *std::min_element(num.begin(), num.end());
// int maxVal = *std::max_element(num.begin(), num.end());
// std::cout << "expected longest: " << maxVal - minVal << std::endl;
// std::cout << "sp.longestSpan(): " << sp.longestSpan() << std::endl;