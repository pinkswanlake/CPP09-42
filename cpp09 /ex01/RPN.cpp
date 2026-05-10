/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asma <asma@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/10 12:19:51 by asma              #+#    #+#             */
/*   Updated: 2026/05/10 12:19:52 by asma             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

RPN::RPN() {}

RPN::RPN(const RPN &src) { (void)src; }

RPN	&RPN::operator=(const RPN &src)
{
	(void)src;
	return *this;
}

RPN::~RPN() {}

bool	RPN::isOperator(const std::string &token) const
{
	return (token == "+" || token == "-" || token == "*" || token == "/");
}

bool	RPN::isNumber(const std::string &token) const
{
	if (token.empty())
		return false;
	if (token.size() == 1 && std::isdigit(static_cast<unsigned char>(token[0])))
		return true;
	return false;
}

void	RPN::evaluate(const std::string &expression) const
{
	std::stack<long>	stk;
	std::istringstream	iss(expression);
	std::string			token;

	while (iss >> token)
	{
		if (isNumber(token))
		{
			stk.push(static_cast<long>(token[0] - '0'));
		}
		else if (isOperator(token))
		{
			if (stk.size() < 2)
				throw std::runtime_error("Error");
			long	b = stk.top(); stk.pop();
			long	a = stk.top(); stk.pop();
			long	result = 0;
			if (token == "+")
				result = a + b;
			else if (token == "-")
				result = a - b;
			else if (token == "*")
				result = a * b;
			else if (token == "/")
			{
				if (b == 0)
					throw std::runtime_error("Error: division by zero.");
				result = a / b;
			}
			stk.push(result);
		}
		else
		{
			throw std::runtime_error("Error");
		}
	}
	if (stk.size() != 1)
		throw std::runtime_error("Error");
	std::cout << stk.top() << std::endl;
}
