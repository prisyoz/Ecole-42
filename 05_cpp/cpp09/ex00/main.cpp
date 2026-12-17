/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 15:53:10 by pang              #+#    #+#             */
/*   Updated: 2026/11/29 15:53:11 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cerr << "Error: Could not open file" << std::endl;
		return 1;
	}

	std::ifstream inFile(argv[1]);

	if (!inFile.is_open())
	{
		std::cerr << "Error: Cannot open input file" << std::endl;
		return 1;
	}	

	std::ifstream dbFile("data.csv");

	if (!dbFile.is_open())
	{
		std::cerr << "Error: Cannot open data.csv file" << std::endl;
		return 1;
	}

	std::cout << std::setprecision(10);
	
	BitcoinExchange btc;
	btc.stripHeader(dbFile);
	std::string dbline;
	while (std::getline(dbFile, dbline))
		btc.parseInput(dbline, ",");
	dbFile.close();

	btc.stripHeader(inFile);
	btc.processInput(inFile);
	inFile.close();	

	return 0;
}