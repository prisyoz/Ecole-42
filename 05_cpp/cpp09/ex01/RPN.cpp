/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 15:53:17 by pang              #+#    #+#             */
/*   Updated: 2026/12/11 23:14:43 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

RPN::RPN() : _value() {}

RPN::RPN(const RPN& src) : _value(src._value) {}

RPN& RPN::operator=(const RPN& src)
{
	if (this != &src)
		_value = src._value;
	return *this;
}

RPN::~RPN() {}

int RPN::getResult() const
{
	if (_value.empty())
		return 0;
	return _value.top();
}

std::ostream& operator<<(std::ostream& os, const RPN& r)
{
	os << r.getResult();
	return os;
}

void RPN::parseRPN(const std::string& expression)
{
	std::istringstream num(expression);
	std::string token;
	bool hasOperator = false;

	while (!_value.empty())
		_value.pop();

	if (expression.length() == 1)
	{
		std::cout << expression << std::endl;
		return ;
	}

	while (num >> token)
	{
		if (DEBUG)
			std::cout << token << std::endl;

		if (token.length() == 1 && std::isdigit(token[0]))
		{
			int val = token[0] - '0';
			_value.push(val);
		}
		else if (token == "+" || token == "-" || token == "*" || token == "/")
		{
			calculateOperation(token);
			hasOperator = true;
		}
		else
		{
			std::cerr << "Errror" << std::endl;
			return ;
		}
	}

	if (_value.size() != 1 || !hasOperator)
	{
		if (DEBUG)
			std::cout << "need Operator\n";
		throw std::runtime_error("Error");
	}
	else
	{
		if (DEBUG)
			std::cout << "output\n";
		std::cout << _value.top() << std::endl;
	}

}

void RPN::calculateOperation(std::string token)
{
	if (_value.size() < 2)
	{
		if (DEBUG)
			std::cout << "value_size\n";
		throw std::runtime_error("Error");
	}
	
	int b = _value.top();
	_value.pop();

	int a = _value.top();
	_value.pop();

	if (token == "+")
		_value.push(a + b);
	else if (token == "-")
		_value.push(a - b);
	else if (token == "*")
		_value.push(a * b);
	else if (token == "/")
	{
		if (b == 0)
			throw std::runtime_error("Error");
		_value.push(a / b);
	}
}