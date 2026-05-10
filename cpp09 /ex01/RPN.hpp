/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asma <asma@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/10 12:19:55 by asma              #+#    #+#             */
/*   Updated: 2026/05/10 12:19:56 by asma             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
# define RPN_HPP

# include <stack>
# include <string>
# include <iostream>
# include <sstream>
# include <stdexcept>

class RPN
{
	public:
		RPN();
		RPN(const RPN &src);
		RPN	&operator=(const RPN &src);
		~RPN();

		void	evaluate(const std::string &expression) const;

	private:
		bool	isOperator(const std::string &token) const;
		bool	isNumber(const std::string &token) const;
};

#endif
