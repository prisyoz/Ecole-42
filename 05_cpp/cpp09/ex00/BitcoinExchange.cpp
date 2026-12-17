/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 15:52:54 by pang              #+#    #+#             */
/*   Updated: 2026/11/29 15:52:55 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() : _database() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& src) : _database(src._database) {}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& src)
{
	if (this != &src)
		_database = src._database;
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

// sets the pointer to the next line
void BitcoinExchange::stripHeader(std::istream &stream)
{
	stream.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool BitcoinExchange::splitLine(const std::string& line, const std::string& delim, std::string& key, std::string& value)
{
	std::string::size_type delim_pos = line.find(delim);
	if (delim_pos == std::string::npos)
		return false;

	key = line.substr(0, delim_pos);
	value = line.substr(delim_pos + delim.length());
	return true;
}

// parse the date and value
void BitcoinExchange::parseInput(std::string line, std::string delim)
{
	std::string key, value_str;
	double value;

	if (splitLine(line, delim, key, value_str))
	{
		value = std::strtod(value_str.c_str(), NULL);
		_database[key] = value;
	}
}

bool BitcoinExchange::isValidDate(const std::string& date)
{
	if (date.length() != 10 || date[4] != '-' || date[7] != '-')
		return false;

	std::string y_str = date.substr(0, 4);
	std::string m_str = date.substr(5, 2);
	std::string d_str = date.substr(8, 2);

	int year = std::atoi(y_str.c_str());
	int month = std::atoi(m_str.c_str());
	int day = std::atoi(d_str.c_str());

	if (month < 1 || month > 12)
		return false;

	int day_month[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	// leap year
	if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
		day_month[2] = 29;

	if (day < 1 || day > day_month[month])
		return false;
	return true;
}

void BitcoinExchange::processInput(std::istream &stream)
{
	std::string line, key, value_str;

	while (std::getline(stream, line))
	{
		if (line.empty())
			continue ;
		if (!splitLine(line, " | ", key, value_str))
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue ;
		}

		if (!isValidDate(key))
		{
			std::cerr << "Error: bad input => " << key << std::endl;
			continue ; 
		}
		
		double value = std::strtod(value_str.c_str(), NULL);
		if (value < 0)
		{
			std::cerr << "Error: not a positive number." << std::endl;
			continue ;
		}
		else if (value > 1000)
		{
			std::cerr << "Error: too large a number." << std::endl;
			continue ;
		}

		double rate = getExchange(key);
		if (rate >= 0)
			std::cout << key << " => " << value << " = " << (value * rate) << std::endl;
	}
}

// look at the line from input, match against data.csv iterate
// cannot find look lower.bound()
double BitcoinExchange::getExchange(const std::string& date)
{
	std::map<std::string, double>::iterator it = _database.find(date);
	if (it != _database.end())
		return it->second;
	
	// if doesn't exist
	it = _database.lower_bound(date);
	if (it == _database.begin())
	{
		std::cout << "Error: bad input => " << date << std::endl;
		return -1.0;
	}
	--it;
	if (DEBUG)
		std::cout << "Using closest lowest date: " << it->first << std::endl;
	return it->second;
}

