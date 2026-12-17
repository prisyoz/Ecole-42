/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 21:12:14 by pang              #+#    #+#             */
/*   Updated: 2026/10/13 20:07:38 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "easyfind.hpp"

#include <list>
#include <stack>

int main(void)
{
	{    
		std::vector<int> A;

		A.push_back(5);
		A.push_back(85);
		A.push_back(46);
		A.push_back(175);
		A.push_back(85);
		
		std::vector<int>::iterator it = A.begin();
		while (it != A.end())
			std::cout << *it++ << " ";

		std::cout << "\nExisting num test\n";
		try
		{
			std::vector<int>::iterator b = easyfind(A, 85);
			std::cout << *b << std::endl;
			std::cout << "index: " << std::distance(A.begin(), b) << std::endl;
		} 
		catch (const std::exception& e)
		{
			std::cerr << e.what() << std::endl;
		}

		try
		{
			std::vector<int>::iterator c = easyfind(A, 78);
			std::cout << *c << std::endl;
			std::cout << "index: " << std::distance(A.begin(), c) << std::endl;
		} 
		catch (const std::exception& e)
		{
			std::cerr << e.what() << std::endl;
		}

		std::vector<int> empty;
		try
		{
			easyfind(empty, 5);
		}
		catch(const std::exception& e) 
		{
			std::cerr << "\nempty container\n" << e.what() << std::endl;
		}
	}

	{
		std::cout << "\nList container\n";
		std::list<int> A;

		A.push_back(5);
		A.push_back(85);
		A.push_back(46);
		A.push_back(175);
		A.push_back(85);
		
		std::list<int>::iterator it = A.begin();
		while (it != A.end())
			std::cout << *it++ << " ";

		std::cout << "\nExisting num test\n";
		try
		{
			std::list<int>::iterator b = easyfind(A, 46);
			std::cout << *b << std::endl;
			std::cout << "index: " << std::distance(A.begin(), b) << std::endl;
		} 
		catch (const std::exception& e)
		{
			std::cerr << e.what() << std::endl;
		}

		try
		{
			std::list<int>::iterator c = easyfind(A, 78);
			std::cout << *c << std::endl;
			std::cout << "index: " << std::distance(A.begin(), c) << std::endl;
		} 
		catch (const std::exception& e)
		{
			std::cerr << e.what() << std::endl;
		}

		std::vector<int> empty;
		try
		{
			easyfind(empty, 5);
		}
		catch(const std::exception& e) 
		{
			std::cerr << "\nempty container\n" << e.what() << std::endl;
		}
	}

	{
		std::cout << "\nDeque container\n";
		std::deque<int> A;

		A.push_back(5);
		A.push_back(85);
		A.push_back(46);
		A.push_back(175);
		A.push_back(85);
		
		std::deque<int>::iterator it = A.begin();
		while (it != A.end())
			std::cout << *it++ << " ";

		std::cout << "\nExisting num test\n";
		try
		{
			std::deque<int>::iterator b = easyfind(A, 175);
			std::cout << *b << std::endl;
			std::cout << "index: " << std::distance(A.begin(), b) << std::endl;
		} 
		catch (const std::exception& e)
		{
			std::cerr << e.what() << std::endl;
		}
		try
		{
			std::deque<int>::iterator c = easyfind(A, 78);
			std::cout << *c << std::endl;
			std::cout << "index: " << std::distance(A.begin(), c) << std::endl;
		} 
		catch (const std::exception& e)
		{
			std::cerr << e.what() << std::endl;
		}

		std::deque<int> empty;
		try
		{
			easyfind(empty, 5);
		}
		catch(const std::exception& e) 
		{
			std::cerr << "\nempty container\n" << e.what() << std::endl;
		}
	}

    return 0;
}