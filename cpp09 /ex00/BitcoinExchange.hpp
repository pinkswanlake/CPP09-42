/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asma <asma@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/10 12:19:22 by asma              #+#    #+#             */
/*   Updated: 2026/05/10 12:19:23 by asma             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <map>
# include <string>
# include <iostream>
# include <fstream>
# include <sstream>
# include <stdexcept>
# include <cctype>
# include <cstdlib>

class BitcoinExchange
{
	public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange &src);
		BitcoinExchange	&operator=(const BitcoinExchange &src);
		~BitcoinExchange();

		void	loadDatabase(const std::string &csvFile);
		void	processInput(const std::string &inputFile) const;

	private:
		std::map<std::string, double>	_db;

		bool	isValidDate(const std::string &date) const;
		bool	isValidValue(const std::string &valStr, double &out) const;
		double	getRate(const std::string &date) const;
};

#endif
