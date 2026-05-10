/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asma <asma@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/10 12:19:15 by asma              #+#    #+#             */
/*   Updated: 2026/05/10 12:19:16 by asma             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &src) : _db(src._db) {}

BitcoinExchange	&BitcoinExchange::operator=(const BitcoinExchange &src)
{
	if (this == &src)
		return *this;
	_db = src._db;
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

static bool	isLeapYear(int y)
{
	return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

static int	daysInMonth(int month, int year)
{
	int	days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if (month == 2 && isLeapYear(year))
		return 29;
	return days[month - 1];
}

bool	BitcoinExchange::isValidDate(const std::string &date) const
{
	if (date.size() != 10)
		return false;
	if (date[4] != '-' || date[7] != '-')
		return false;
	for (int i = 0; i < 10; i++)
	{
		if (i == 4 || i == 7)
			continue;
		if (!std::isdigit(static_cast<unsigned char>(date[i])))
			return false;
	}
	int	year  = std::atoi(date.substr(0, 4).c_str());
	int	month = std::atoi(date.substr(5, 2).c_str());
	int	day   = std::atoi(date.substr(8, 2).c_str());
	if (year < 1 || month < 1 || month > 12 || day < 1)
		return false;
	if (day > daysInMonth(month, year))
		return false;
	return true;
}

bool	BitcoinExchange::isValidValue(const std::string &valStr, double &out) const
{
	if (valStr.empty())
		return false;
	std::size_t	start = 0;
	if (valStr[0] == '+' || valStr[0] == '-')
		start = 1;
	if (start == valStr.size())
		return false;
	bool	hasDot = false;
	for (std::size_t i = start; i < valStr.size(); i++)
	{
		if (valStr[i] == '.')
		{
			if (hasDot)
				return false;
			hasDot = true;
		}
		else if (!std::isdigit(static_cast<unsigned char>(valStr[i])))
			return false;
	}
	std::istringstream	iss(valStr);
	iss >> out;
	return !iss.fail();
}

double	BitcoinExchange::getRate(const std::string &date) const
{
	std::map<std::string, double>::const_iterator	it = _db.lower_bound(date);
	if (it == _db.end() || it->first != date)
	{
		if (it == _db.begin())
			return -1.0;
		--it;
	}
	return it->second;
}

void	BitcoinExchange::loadDatabase(const std::string &csvFile)
{
	std::ifstream	file(csvFile.c_str());
	if (!file.is_open())
		throw std::runtime_error("Error: could not open database file.");
	std::string	line;
	if (!std::getline(file, line))
		throw std::runtime_error("Error: database is empty.");
	while (std::getline(file, line))
	{
		if (line.empty())
			continue;
		std::size_t	comma = line.find(',');
		if (comma == std::string::npos)
			continue;
		std::string	date    = line.substr(0, comma);
		std::string	rateStr = line.substr(comma + 1);
		if (!isValidDate(date))
			continue;
		std::istringstream	iss(rateStr);
		double				rate;
		iss >> rate;
		if (iss.fail())
			continue;
		_db[date] = rate;
	}
	if (_db.empty())
		throw std::runtime_error("Error: database has no valid entries.");
}

void	BitcoinExchange::processInput(const std::string &inputFile) const
{
	std::ifstream	file(inputFile.c_str());
	if (!file.is_open())
	{
		std::cerr << "Error: could not open file." << std::endl;
		return ;
	}
	std::string	line;
	if (!std::getline(file, line))
	{
		std::cerr << "Error: input file is empty." << std::endl;
		return ;
	}
	while (std::getline(file, line))
	{
		if (line.empty())
			continue;
		std::size_t	sep = line.find(" | ");
		if (sep == std::string::npos)
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}
		std::string	date   = line.substr(0, sep);
		std::string	valStr = line.substr(sep + 3);
		if (!isValidDate(date))
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}
		double	value;
		if (!isValidValue(valStr, value))
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}
		if (value < 0.0)
		{
			std::cerr << "Error: not a positive number." << std::endl;
			continue;
		}
		if (value > 1000.0)
		{
			std::cerr << "Error: too large a number." << std::endl;
			continue;
		}
		double	rate = getRate(date);
		if (rate < 0.0)
		{
			std::cerr << "Error: no exchange rate available for => " << date << std::endl;
			continue;
		}
		std::cout << date << " => " << value << " = " << (value * rate) << std::endl;
	}
}
