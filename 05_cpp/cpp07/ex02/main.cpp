/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/04 00:04:49 by pang              #+#    #+#             */
/*   Updated: 2026/07/12 14:48:50 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Array.hpp"

int main(void)
{
	{
		std::cout << "=== Constructor test ===\n";
		Array<int> emptyArray;
		Array<int> arr(3);
		for (int i = 0; i < 3; i++)
		{
			
			arr[i] = (i + 1) * 5;
		}

		Array<int> copy(arr);
		Array<int> assign;

		std::cout << "empty array: " << emptyArray << std::endl;
		std::cout << "num array: " << arr[0] << " " << arr[1] << " " << arr[2] << std::endl;
		std::cout << "copy: " << copy << std::endl;
		std::cout << "assign before: " << assign << std::endl;
		assign = copy;	
		std::cout << "assign after: " << assign << std::endl;

		std::cout << "\n=== Deep copy ===\n";
		std::cout << "num array: " << arr << std::endl;
		std::cout << "copy before: " << arr << std::endl;
		copy[0] = 999;
		std::cout << "num array: " << arr << std::endl;
		std::cout << "copy after: " << copy << std::endl;

		std::cout << "\n=== Error handling ===\n";
		try
		{
			std::cout << "Accessing valid index 2\n";
			std::cout << arr[2] << std::endl;
		}
		catch(const std::exception& e)
		{
			std::cerr << e.what() << '\n';
		}
		try
		{
			std::cout << "Accessing invalid index 3\n";
			std::cout << arr[3] << std::endl;
		}
		catch(const std::exception& e)
		{
			std::cerr << e.what() << '\n';
		}

		try
		{
			std::cout << "Accessing invalid index -5\n";
			std::cout << arr[-5] << std::endl;
		}
		catch(const std::exception& e)
		{
			std::cerr << e.what() << '\n';
		}
	}
	{
		std::cout << "\n=== Const Array test===\n";
		Array<int> arr(3);
		for (int i = 0; i < 3; i++)
			arr[i] = (i + 1) * 5 + 2;

		const Array<int> consta(arr);
		std::cout << "Const array elements: " << consta[0] << " " << consta[1] << " " << consta[2] << std::endl;
	}

	{
		std::cout << "\n=== String Array test===\n";
		Array<std::string> strArr(3);
		strArr[0] = "hello";
		strArr[1] = "hey123";
		strArr[2] = "!";

		const Array<std::string> consta(strArr);
		std::cout << "strArr: " << strArr << std::endl;
		std::cout << "constaArr: " << constaArr << std::endl;
	}
}