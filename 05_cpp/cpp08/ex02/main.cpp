/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 21:12:43 by pang              #+#    #+#             */
/*   Updated: 2026/10/13 20:07:40 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "MutantStack.hpp"

#include <list>

int main()
{
	{
		std::cout << "\n=== Subject test ===\n";
		MutantStack<int> mstack;
		mstack.push(5);
		mstack.push(17);
		std::cout << "top " << mstack.top() << "\n" << std::endl;
		mstack.pop();
		std::cout << "size " << mstack.size() << std::endl;
		mstack.push(3);
		mstack.push(5);
		mstack.push(737);
		//[...]
		mstack.push(0);
		MutantStack<int>::iterator it = mstack.begin();
		MutantStack<int>::iterator ite = mstack.end();
		++it;
		--it;
		while (it != ite)
		{
			std::cout << *it << std::endl;
			++it;
		}
		std::stack<int> s(mstack); 

		std::cout << std::endl;
		const MutantStack<int>& const_stack = mstack;
		MutantStack<int>::const_iterator iter = const_stack.begin();
		MutantStack<int>::const_iterator itera = const_stack.end();
		++iter;
		--iter;
		while (iter != itera)
		{
			std::cout << *iter << std::endl;
			++iter;
		}
	}

	{
		std::cout << "\n=== List with const test ===\n";
		std::list<int> mstack;
		mstack.push_back(5);
		mstack.push_back(17);
		std::cout << "top " << mstack.back() << "\n" << std::endl;
		mstack.pop_back();
		std::cout << "size " << mstack.size() << "\n" << std::endl;
		mstack.push_back(3);
		mstack.push_back(5);
		mstack.push_back(737);

		mstack.push_back(0);
		std::list<int>::iterator it = mstack.begin();
		std::list<int>::iterator ite = mstack.end();
		++it;
		--it;
		while (it != ite)
		{
			std::cout << *it << std::endl;
			++it;
		}
		std::list<int> s(mstack);
	}

	{
		std::cout << "\n=== Constructor tests ===\n";
		MutantStack<int> a;
		MutantStack<int> b;

		a.push(123);
		a.push(24);
		a.push(4);
		std::cout << "a size: " << a.size() << std::endl;
		std::cout << "b size: " << b.size() << std::endl;

		MutantStack<int> c(a);
		std::cout << "c size: " << c.size() << std::endl;

		b = a;
		std::cout << "b size: " << b.size() << std::endl;
		b.pop();
		c.push(57);

		std::cout << std::endl;
		for (MutantStack<int>::iterator it = a.begin(); it != a.end(); ++it)
			std::cout << "arr a: " << *it << std::endl;
		std::cout << std::endl;
		for (MutantStack<int>::iterator it = b.begin(); it != b.end(); ++it)
			std::cout << "arr b: " << *it << std::endl;
		std::cout << std::endl;
		for (MutantStack<int>::iterator it = c.begin(); it != c.end(); ++it)
			std::cout << "arr c: " << *it << std::endl;
	}
	return 0;
}