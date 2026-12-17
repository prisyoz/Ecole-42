/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 15:53:02 by pang              #+#    #+#             */
/*   Updated: 2026/11/29 15:53:03 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BitcoinEXCHANGE_HPP
# define BitcoinEXCHANGE_HPP

#include <iostream>
#include <algorithm>
#include <map>
#include <fstream>
#include <string>
#include <limits>
#include <sstream>
#include <cctype>
#include <iomanip>

#define DEBUG 0

// map -> cannot store duplicate key
class BitcoinExchange
{
	private:
		std::map<std::string, double> _database;
		
	public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange& src);
		BitcoinExchange& operator=(const BitcoinExchange& src);
		~BitcoinExchange();

		void	stripHeader(std::istream &stream);
		void	parseInput(const std::string file, std::string delim);
		void	processInput(std::istream &stream);
		bool	splitLine(const std::string& line, const std::string& delim, std::string& key, std::string& value);
		bool	isValidDate(const std::string& date);
		double	getExchange(const std::string& date);
};

#endif