/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mipinhei <mipinhei@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 15:16:36 by mipinhei          #+#    #+#             */
/*   Updated: 2026/09/30 15:31:54 by mipinhei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
#define RPN_HPP

#include <string>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <stack>
#include <list>
#include <cctype>
#include <limits>

class RPN{
    private:
        std::stack<long, std::list<long> > _stack;

        bool _isOperator(char c) const;
        void _applyOperator(char op);

    public:
        RPN();
        RPN(const RPN& copy);
        RPN& operator=(const RPN& copy);
        ~RPN();

        void evaluate(const std::string& expression);
        void printResult() const;
};

#endif