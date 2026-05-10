/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asma <asma@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/10 12:20:18 by asma              #+#    #+#             */
/*   Updated: 2026/05/10 12:20:19 by asma             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <vector>
# include <deque>
# include <string>
# include <iostream>
# include <sstream>
# include <stdexcept>
# include <ctime>
# include <algorithm>

class PmergeMe
{
	public:
		PmergeMe();
		PmergeMe(const PmergeMe &src);
		PmergeMe	&operator=(const PmergeMe &src);
		~PmergeMe();

		void	run(int argc, char **argv);

	private:
		std::vector<int>	_vec;
		std::deque<int>		_deq;

		void	parseInput(int argc, char **argv);

		void	mergeInsertVector(std::vector<int> &v);
		void	insertionSortVector(std::vector<int> &v, int value);

		void	mergeInsertDeque(std::deque<int> &d);
		void	insertionSortDeque(std::deque<int> &d, int value);

		void	printSequence(const std::vector<int> &v) const;
		void	printSequence(const std::deque<int> &d) const;
};

#endif
