/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mipinhei <mipinhei@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 17:16:36 by mipinhei          #+#    #+#             */
/*   Updated: 2026/02/24 17:21:54 by mipinhei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <string>
#include <iostream>
#include <fstream>
#include <map>
#include <cstdlib>
#include <cctype>
#include <stdexcept>

class BitcoinExchange{
    private:
        std::map<std::string, double> _database;

        void _loadDatabase(const std::string& dbPath);
        bool _isValidDate(const std::string& date) const;
        bool _isValidValue(const std::string& valStr, double& val) const;
        bool _validateInputValue(const std::string& valStr, double& value) const;
        void _processLine(const std::string& line);
        void _executeLookup(const std::string& date, double value) const;

    public:
        BitcoinExchange();
        BitcoinExchange(const std::string& dbPath);
        BitcoinExchange(const BitcoinExchange &other);
        BitcoinExchange &operator=(const BitcoinExchange &other);
        ~BitcoinExchange();

        void run(const std::string& inputFile);
};

#endif