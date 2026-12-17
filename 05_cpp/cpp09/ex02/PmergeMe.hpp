/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pang <pang@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:47:03 by pang              #+#    #+#             */
/*   Updated: 2026/12/01 19:47:39 by pang             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

#include <iostream>
#include <sstream>
#include <vector>
#include <climits>
#include <cstdlib>
#include <deque>
#include <sys/time.h>
#include <algorithm>
#include <iomanip>

#define DEBUG 1

bool check_digits(std::string str);
int parse_argument(char **argv, std::vector<int> &arr, int argc);
double getTime();

template<typename T>
void printTruncated(const std::string &prefix, const T &c)
{
	std::cout << prefix;

	for (size_t i = 0; i < c.size(); ++i)
		std::cout << c[i] << " ";

	std::cout << std::endl;
}

template<typename T>
void printArr(const T &arr)
{
	for (size_t i = 0; i < arr.size(); i++)
		std::cout << arr[i] << " ";
	std::cout << std::endl;
}

template<typename T, typename J>
void debugging(const J &jacob, const typename T::value_type &straggler, const T &winner, const T &loser)
{
	std::cout << "jacob: ";
	printArr(jacob);
	std::cout << "straggler: " << straggler << std::endl;
	std::cout << "winner: ";
	printArr(winner);
	std::cout << "loser: ";
	printArr(loser);
	std::cout << std::endl;
}

template <typename T>
void fordJohnson(T &arr)
{
	typedef typename T::value_type valueType;
	typedef std::pair<valueType, valueType> pairType;

    // Base case: arrays of size 0 or 1 are already sorted
    if (arr.size() <= 1)
        return;

    // 1. Handle odd element count (straggler)
    bool has_straggler = (arr.size() % 2 != 0);
    valueType straggler = valueType();
    if (has_straggler)
    {
        straggler = arr.back();
        arr.pop_back();
    }

    // 2. Create pairs — first = winner (larger), second = loser (smaller)
    std::vector<pairType> pairs;
    pairs.reserve(arr.size() / 2);

	typename T::iterator it = arr.begin();
	for (size_t i = 0; i < arr.size(); i += 2)
	{
		valueType first_val = *it;
		++it;
		valueType second_val = *it;
		++it;

		if (first_val > second_val)
			pairs.push_back(std::make_pair(first_val, second_val));
		else
			pairs.push_back(std::make_pair(second_val, first_val));
	}

    // 3. Extract winners into a new container and recursively sort them
    T winner;
    for (size_t i = 0; i < pairs.size(); i++)
		winner.push_back(pairs[i].first);

	if (DEBUG)
    {
        std::cout << "winner: ";
        printArr(winner);

        std::cout << "loser:  ";
        for (size_t i = 0; i < pairs.size(); ++i)
            std::cout << pairs[i].second << " ";
        std::cout << std::endl;

        if (has_straggler)
            std::cout << "straggler: " << straggler << std::endl;
        else
            std::cout << "straggler: none" << std::endl;
    }

    fordJohnson(winner);

	// 4. Reorder pairs to match the sorted winners (handles duplicates)
    std::vector<pairType> sorted_pairs;
    sorted_pairs.reserve(pairs.size());
    std::vector<bool> used(pairs.size(), false);

    for (typename T::iterator w_it = winner.begin(); w_it != winner.end(); ++w_it)
    {
        for (size_t i = 0; i < pairs.size(); i++)
        {
            if (!used[i] && pairs[i].first == *w_it)
            {
                sorted_pairs.push_back(pairs[i]);
                used[i] = true;
                break;
            }
        }
    }
	// Swap the pointers
    pairs.swap(sorted_pairs);

/* 	if (DEBUG)
    {
        std::cout << "winner: ";
        printArr(winner);

        std::cout << "loser:  ";
        for (size_t i = 0; i < pairs.size(); ++i)
            std::cout << pairs[i].second << " ";
        std::cout << std::endl;

        if (has_straggler)
            std::cout << "straggler: " << straggler << std::endl;
        else
            std::cout << "straggler: none" << std::endl;
    } */

    // 4. Insert b1 (pairs[0].second) into winner
    // b1 is inserted before its paired winner (a1)
    typename T::iterator upper_b1 = std::find(winner.begin(), winner.end(), pairs[0].first);
    typename T::iterator pos_b1 = std::lower_bound(winner.begin(), upper_b1, pairs[0].second);
    winner.insert(pos_b1, pairs[0].second);

    // 5. Jacobsthal Insertion Sequence
    size_t pairs_size = pairs.size();
    if (pairs_size > 1)
    {
        std::vector<size_t> jacob;
        jacob.push_back(1);
        jacob.push_back(3);
        while (jacob.back() < pairs_size)
            jacob.push_back(jacob[jacob.size() - 1] + 2 * jacob[jacob.size() - 2]);

        std::vector<bool> inserted(pairs_size, false);
        inserted[0] = true; // b1 is already inserted above!

        for (size_t n = 1; n < jacob.size(); n++)
        {
            size_t end = std::min(jacob[n] - 1, pairs_size - 1);
            size_t start = jacob[n - 1]; // Start boundary for current group

            for (size_t k = end; k >= start && k < pairs_size; k--)
            {
                if (!inserted[k])
                {
                    // Search limit is the position of its paired winner (pairs[k].first)
                    typename T::iterator upper = std::find(winner.begin(), winner.end(), pairs[k].first);
                    typename T::iterator pos = std::lower_bound(winner.begin(), upper, pairs[k].second);
                    winner.insert(pos, pairs[k].second);
                    inserted[k] = true;
                }
                if (k == 0) break;
            }
        }
    }

    // 6. Insert straggler if one exists
    if (has_straggler)
    {
        typename T::iterator pos = std::lower_bound(winner.begin(), winner.end(), straggler);
        winner.insert(pos, straggler);
    }

    // 7. Update original container with sorted result
    arr = winner;
}


#endif