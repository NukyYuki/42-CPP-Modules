/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mipinhei <mipinhei@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 17:16:44 by mipinhei          #+#    #+#             */
/*   Updated: 2026/02/24 17:16:45 by mipinhei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"



BitcoinExchange::BitcoinExchange(){
    _loadDatabase("data.csv");
}

BitcoinExchange::BitcoinExchange(const std::string& dbPath){
    _loadDatabase(dbPath);
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other){
    *this = other;
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other){
    if (this != &other){
    	this->_database = other._database;
    }
    return *this;
}

BitcoinExchange::~BitcoinExchange(){
    
}

void BitcoinExchange::_loadDatabase(const std::string& dbPath){
    std::string line;
    std::ifstream dbFile;

    dbFile.open(dbPath.c_str());
    if (!dbFile.is_open()){
        throw std::runtime_error("Error: Could not open File: " + dbPath);
	}
	std::getline(dbFile, line);
	if (line != "date,exchange_rate")
		throw std::runtime_error("Error: Invalid database format");
    while (std::getline(dbFile, line))
        this->_processLine(line);
}

void BitcoinExchange::_processLine(const std::string& line) {
    size_t pos = line.find(',');
    double value;
    std::string date;
    
    if (pos != std::string::npos) {
        date = line.substr(0, pos);
        if (!_isValidDate(date))
            throw std::runtime_error("Error: Invalid date format in database: " + date);
        if (!_isValidValue(line.substr(pos + 1), value))
            throw std::runtime_error("Error: Invalid value format in database: " + line.substr(pos + 1));
            
        this->_database[date] = value;
    }
}

bool BitcoinExchange::_isValidDate(const std::string& date) const{
	
	if (date.length() != 10 || date[4] != '-' || date[7] != '-')
        return false;
    for (size_t i = 0; i < 10; ++i) {
        if (i == 4 || i == 7)
            continue;
        if (!std::isdigit(static_cast<unsigned char>(date[i])))
            return false;
    }
	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());
	if (year < 0 || month < 1 || month > 12 || day < 1 || day > 31)
		return false;
	int daysInMonth[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
		daysInMonth[2] = 29;
	if (day > daysInMonth[month])
		return false;
    return true;
}

bool BitcoinExchange::_isValidValue(const std::string& valStr, double& val) const{
    if (valStr.empty())
        return false;

    char* endPtr;
    val = std::strtod(valStr.c_str(), &endPtr);

    if (endPtr == valStr.c_str())
        return false;

    if (*endPtr != '\0')
        return false;

    if (val < 0)
        return false;

    return true;
}

void BitcoinExchange::run(const std::string& inputFile){
	
	std::ifstream file(inputFile.c_str());
	if (!file.is_open())
		throw std::runtime_error("Error: Could not open file: " + inputFile);
	
	std::string line;
	bool firstLine = true;

	while (std::getline(file, line)) {
		if (!line.empty() && line[line.size() - 1] == '\r')
			line.erase(line.size() - 1);
		if (firstLine) {
			firstLine = false;
			if (line == "date | value")
				continue;
		}
		if (line.empty())
			continue;
		size_t pipePos = line.find('|');
		if (pipePos == std::string::npos){
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		std::string date = line.substr(0, pipePos);
		std::string valueStr = line.substr(pipePos + 1);

		size_t dateEnd = date.find_last_not_of("\t\r\n ");
		
		if (dateEnd == std::string::npos)
			date.clear();
		else
			date.erase(dateEnd + 1);

		size_t valStart = valueStr.find_first_not_of("\t\r\n ");
		
		if (valStart == std::string::npos)
			valueStr.clear();
		else {
			size_t valEnd = valueStr.find_last_not_of("\t\r\n ");
			valueStr = valueStr.substr(valStart, valEnd - valStart + 1);
		}

		if (!_isValidDate(date)){
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}

		double value;
		if (!_validateInputValue(valueStr, value))
			continue;

		_executeLookup(date, value);
	}
}

void BitcoinExchange::_executeLookup(const std::string& date, double value) const{
	std::map<std::string, double>::const_iterator it = _database.lower_bound(date);

	if (it != _database.end() && it->first == date) {
		std::cout << date << " => " << value << " = " << value * it->second << std::endl;
	} 
	else if (it == _database.begin()){
		std::cout << "Error: date precedes database history => " << date << std::endl;
	}
	else {
		--it;
		std::cout << date << " => " << value << " = " << value * it->second << std::endl;
		}
}

bool BitcoinExchange::_validateInputValue(const std::string& valStr, double& value) const{
	
	if (valStr.empty()) {
		std::cout << "Error: bad input => " << valStr << std::endl;
		return false;
	}

	size_t i = (valStr[0] == '-' || valStr[0] == '+') ? 1 : 0;
	bool hasDigit = false;
	bool hasDot = false;
	for (; i < valStr.size(); ++i) {
		if (std::isdigit(static_cast<unsigned char>(valStr[i])))
			hasDigit = true;
		else if (valStr[i] == '.' && !hasDot)
			hasDot = true;
		else {
			std::cout << "Error: bad input => " << valStr << std::endl;
			return false;
		}
	}
	if (!hasDigit) {
		std::cout << "Error: bad input => " << valStr << std::endl;
		return false;
	}

	char* endPtr;
	value = std::strtod(valStr.c_str(), &endPtr);
	if (endPtr == valStr.c_str() || *endPtr != '\0') {
		std::cout << "Error: bad input => " << valStr << std::endl;
		return false;
	}
	if (value < 0) {
		std::cout << "Error: not a positive number." << std::endl;
		return false;
	}
	if (value == 0.0)
		value = 0.0;
	if (value > 1000) {
		std::cout << "Error: too large a number." << std::endl;
		return false;
	}
	return true;
}