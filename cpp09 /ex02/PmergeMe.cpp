/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asma <asma@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/10 12:20:13 by asma              #+#    #+#             */
/*   Updated: 2026/05/10 12:20:14 by asma             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"
#include <climits>

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &src)
	: _vec(src._vec), _deq(src._deq) {}

PmergeMe	&PmergeMe::operator=(const PmergeMe &src)
{
	if (this == &src)
		return *this;
	_vec = src._vec;
	_deq = src._deq;
	return *this;
}

PmergeMe::~PmergeMe() {}

static std::vector<std::size_t>	jacobsthalSequence(std::size_t n)
{
	std::vector<std::size_t>	seq;
	seq.push_back(0);
	if (n == 0)
		return seq;
	seq.push_back(1);
	while (seq.back() < n)
		seq.push_back(seq[seq.size() - 1] + 2 * seq[seq.size() - 2]);
	return seq;
}

void	PmergeMe::insertionSortVector(std::vector<int> &v, int value)
{
	std::vector<int>::iterator	pos =
		std::lower_bound(v.begin(), v.end(), value);
	v.insert(pos, value);
}

void	PmergeMe::mergeInsertVector(std::vector<int> &v)
{
	if (v.size() <= 1)
		return ;

	bool	hasStraggler = (v.size() % 2 != 0);
	int		straggler    = 0;
	if (hasStraggler)
	{
		straggler = v.back();
		v.pop_back();
	}

	std::vector<std::pair<int, int> >	pairs;
	for (std::size_t i = 0; i + 1 < v.size(); i += 2)
	{
		int	a = v[i], b = v[i + 1];
		if (a < b) std::swap(a, b);
		pairs.push_back(std::make_pair(a, b));
	}

	std::vector<int>	mainChain;
	for (std::size_t i = 0; i < pairs.size(); i++)
		mainChain.push_back(pairs[i].first);
	mergeInsertVector(mainChain);

	std::vector<int>	pend;
	for (std::size_t i = 0; i < mainChain.size(); i++)
	{
		for (std::size_t j = 0; j < pairs.size(); j++)
		{
			if (pairs[j].first == mainChain[i])
			{
				pend.push_back(pairs[j].second);
				pairs.erase(pairs.begin() + static_cast<long>(j));
				break;
			}
		}
	}

	if (!pend.empty())
	{
		std::vector<int>::iterator	pos =
			std::lower_bound(mainChain.begin(), mainChain.end(), pend[0]);
		mainChain.insert(pos, pend[0]);
		pend.erase(pend.begin());
	}

	if (!pend.empty())
	{
		std::vector<std::size_t>	jac = jacobsthalSequence(pend.size());
		std::vector<bool>			inserted(pend.size(), false);

		for (std::size_t ji = 2; ji < jac.size() && jac[ji - 1] <= pend.size(); ji++)
		{
			std::size_t	end   = jac[ji] < pend.size() ? jac[ji] : pend.size();
			std::size_t	start = jac[ji - 1];
			for (std::size_t k = end; k > start; k--)
			{
				std::size_t	idx = k - 1;
				if (idx < pend.size() && !inserted[idx])
				{
					std::vector<int>::iterator	pos =
						std::lower_bound(mainChain.begin(), mainChain.end(), pend[idx]);
					mainChain.insert(pos, pend[idx]);
					inserted[idx] = true;
				}
			}
		}
		for (std::size_t i = 0; i < pend.size(); i++)
		{
			if (!inserted[i])
			{
				std::vector<int>::iterator	pos =
					std::lower_bound(mainChain.begin(), mainChain.end(), pend[i]);
				mainChain.insert(pos, pend[i]);
			}
		}
	}

	if (hasStraggler)
		insertionSortVector(mainChain, straggler);

	v = mainChain;
}

void	PmergeMe::insertionSortDeque(std::deque<int> &d, int value)
{
	std::deque<int>::iterator	pos =
		std::lower_bound(d.begin(), d.end(), value);
	d.insert(pos, value);
}

void	PmergeMe::mergeInsertDeque(std::deque<int> &d)
{
	if (d.size() <= 1)
		return ;

	bool	hasStraggler = (d.size() % 2 != 0);
	int		straggler    = 0;
	if (hasStraggler)
	{
		straggler = d.back();
		d.pop_back();
	}

	std::vector<std::pair<int, int> >	pairs;
	for (std::size_t i = 0; i + 1 < d.size(); i += 2)
	{
		int	a = d[i], b = d[i + 1];
		if (a < b) std::swap(a, b);
		pairs.push_back(std::make_pair(a, b));
	}

	std::deque<int>	mainChain;
	for (std::size_t i = 0; i < pairs.size(); i++)
		mainChain.push_back(pairs[i].first);
	mergeInsertDeque(mainChain);

	std::deque<int>	pend;
	for (std::size_t i = 0; i < mainChain.size(); i++)
	{
		for (std::size_t j = 0; j < pairs.size(); j++)
		{
			if (pairs[j].first == mainChain[i])
			{
				pend.push_back(pairs[j].second);
				pairs.erase(pairs.begin() + static_cast<long>(j));
				break;
			}
		}
	}

	if (!pend.empty())
	{
		std::deque<int>::iterator	pos =
			std::lower_bound(mainChain.begin(), mainChain.end(), pend[0]);
		mainChain.insert(pos, pend[0]);
		pend.pop_front();
	}

	if (!pend.empty())
	{
		std::vector<std::size_t>	jac = jacobsthalSequence(pend.size());
		std::vector<bool>			inserted(pend.size(), false);

		for (std::size_t ji = 2; ji < jac.size() && jac[ji - 1] <= pend.size(); ji++)
		{
			std::size_t	end   = jac[ji] < pend.size() ? jac[ji] : pend.size();
			std::size_t	start = jac[ji - 1];
			for (std::size_t k = end; k > start; k--)
			{
				std::size_t	idx = k - 1;
				if (idx < pend.size() && !inserted[idx])
				{
					std::deque<int>::iterator	pos =
						std::lower_bound(mainChain.begin(), mainChain.end(), pend[idx]);
					mainChain.insert(pos, pend[idx]);
					inserted[idx] = true;
				}
			}
		}
		for (std::size_t i = 0; i < pend.size(); i++)
		{
			if (!inserted[i])
			{
				std::deque<int>::iterator	pos =
					std::lower_bound(mainChain.begin(), mainChain.end(), pend[i]);
				mainChain.insert(pos, pend[i]);
			}
		}
	}

	if (hasStraggler)
		insertionSortDeque(mainChain, straggler);

	d = mainChain;
}

void	PmergeMe::printSequence(const std::vector<int> &v) const
{
	for (std::size_t i = 0; i < v.size(); i++)
	{
		if (i) std::cout << " ";
		std::cout << v[i];
	}
	std::cout << std::endl;
}

void	PmergeMe::printSequence(const std::deque<int> &d) const
{
	for (std::size_t i = 0; i < d.size(); i++)
	{
		if (i) std::cout << " ";
		std::cout << d[i];
	}
	std::cout << std::endl;
}

void	PmergeMe::parseInput(int argc, char **argv)
{
	for (int i = 1; i < argc; i++)
	{
		std::string			token(argv[i]);
		std::istringstream	iss(token);
		long				val;

		if (!(iss >> val) || !iss.eof())
			throw std::runtime_error("Error");
		if (val <= 0 || val > INT_MAX)
			throw std::runtime_error("Error");
		_vec.push_back(static_cast<int>(val));
		_deq.push_back(static_cast<int>(val));
	}
}

void	PmergeMe::run(int argc, char **argv)
{
	parseInput(argc, argv);

	std::cout << "Before: ";
	printSequence(_vec);

	std::clock_t	startVec = std::clock();
	mergeInsertVector(_vec);
	std::clock_t	endVec   = std::clock();
	double			timeVec  = static_cast<double>(endVec - startVec)
							/ CLOCKS_PER_SEC * 1000000.0;

	std::clock_t	startDeq = std::clock();
	mergeInsertDeque(_deq);
	std::clock_t	endDeq   = std::clock();
	double			timeDeq  = static_cast<double>(endDeq - startDeq)
							/ CLOCKS_PER_SEC * 1000000.0;

	std::cout << "After:  ";
	printSequence(_vec);

	std::cout << "Time to process a range of " << _vec.size()
		<< " elements with std::vector : " << timeVec << " us" << std::endl;
	std::cout << "Time to process a range of " << _deq.size()
		<< " elements with std::deque  : " << timeDeq << " us" << std::endl;
}
