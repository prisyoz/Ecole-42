/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 15:53:21 by pang              #+#    #+#             */
/*   Updated: 2026/11/29 15:53:22 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
# define RPN_HPP

#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <cstdlib>

#define DEBUG 1

class RPN
{
	private:
		std::stack<int> _value;

	public:
		RPN();
		RPN(const RPN& src);
		RPN& operator=(const RPN& src);
		~RPN();

		int getResult() const;

		void parseRPN(const std::string& expression);
		void calculateOperation(std::string token);
};

std::ostream& operator<<(std::ostream& os, const RPN& r);


#endif