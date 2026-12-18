/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mipinhei <mipinhei@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 15:16:36 by mipinhei          #+#    #+#             */
/*   Updated: 2026/09/30 15:31:54 by mipinhei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

RPN::RPN(){
}

RPN::RPN(const RPN& copy){
		*this = copy;
}
RPN& RPN::operator=(const RPN& copy){
	if (this != &copy){
		this->_stack = copy._stack;
	}
	return *this;
}

RPN::~RPN(){}

void RPN::printResult() const {
	if (_stack.empty())
		throw std::runtime_error("Error");
	std::cout << _stack.top() << std::endl;
}

bool RPN::_isOperator(char c) const {
	return (c == '+' || c == '-' || c == '*' || c == '/');
}

void RPN::_applyOperator(char op) {
	if (_stack.size() < 2)
		throw std::runtime_error("Error");

	long b = _stack.top();
	_stack.pop();
	long a = _stack.top();
	_stack.pop();

	const long maxVal = std::numeric_limits<long>::max();
	const long minVal = std::numeric_limits<long>::min();

	if (op == '+') {
		if ((b > 0 && a > maxVal - b) || (b < 0 && a < minVal - b))
			throw std::runtime_error("Error");
		_stack.push(a + b);
	}
	else if (op == '-') {
		if ((b < 0 && a > maxVal + b) || (b > 0 && a < minVal + b))
			throw std::runtime_error("Error");
		_stack.push(a - b);
	}
	else if (op == '*') {
		if (a > 0) {
			if ((b > 0 && a > maxVal / b) || (b < 0 && b < minVal / a))
				throw std::runtime_error("Error");
		}
		else if (a < 0) {
			if ((b > 0 && a < minVal / b) || (b < 0 && a < maxVal / b))
				throw std::runtime_error("Error");
		}
		_stack.push(a * b);
	}
	else if (op == '/') {
		if (b == 0 || (a == minVal && b == -1))
			throw std::runtime_error("Error");
		_stack.push(a / b);
	}
}

void RPN::evaluate(const std::string& expression) {
	while (!_stack.empty())
		_stack.pop();

	std::istringstream iss(expression);
	std::string token;

	while (iss >> token) {
		if (token.length() != 1)
			throw std::runtime_error("Error");
		unsigned char c = static_cast<unsigned char>(token[0]);
		if (std::isdigit(c))
			_stack.push(token[0] - '0');
		else if (_isOperator(token[0]))
			_applyOperator(token[0]);
		else
			throw std::runtime_error("Error");
	}
	if (_stack.size() != 1)
		throw std::runtime_error("Error");
}