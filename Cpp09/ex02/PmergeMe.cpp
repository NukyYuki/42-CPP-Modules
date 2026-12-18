/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mipinhei <mipinhei@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 15:16:36 by mipinhei          #+#    #+#             */
/*   Updated: 2026/10/31 15:31:54 by mipinhei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

PmergeMe::PmergeMe() {

}

PmergeMe::~PmergeMe() {

}

PmergeMe::PmergeMe(const PmergeMe &other) {
	*this = other;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other) {
	if (this != &other) {
		this->_vec = other._vec;
		this->_deq = other._deq;
    }
	return *this;
}

PmergeMe::VectorPairComp::VectorPairComp(const std::vector<int> &c, int sz)
	: container(c), pairSize(sz) {}

bool PmergeMe::VectorPairComp::operator()(int indexA, int indexB) const {
	return container[(indexA + 1) * pairSize - 1]
		 < container[(indexB + 1) * pairSize - 1];
}

PmergeMe::DequePairComp::DequePairComp(const std::deque<int> &c, int sz)
	: container(c), pairSize(sz) {}

bool PmergeMe::DequePairComp::operator()(int indexA, int indexB) const {
	return container[(indexA + 1) * pairSize - 1]
		 < container[(indexB + 1) * pairSize - 1];
}

void PmergeMe::_validateInput(int argc, char **argv) const{
    bool hasNumbers = false;

    for (int i = 1; i < argc; ++i) {
        std::istringstream input(argv[i]);
        std::string token;
        while (input >> token) {
            hasNumbers = true;
            for (size_t j = 0; j < token.size(); j++){
                if (!std::isdigit(static_cast<unsigned char>(token[j])))
					throw InvalidArgument();
            }
            char *endPtr = NULL;
			long val = std::strtol(token.c_str(), &endPtr, 10);
			if (*endPtr != '\0' || val <= 0 || val > INT_MAX)
				throw InvalidArgument();
        }
    }
    if (!hasNumbers)
        throw InvalidArgument();
}

void PmergeMe::_fillVector(int argc, char **argv){
    _vec.clear();
    for (int i = 1; i < argc; ++i) {
        std::istringstream input(argv[i]);
        std::string token;
        while (input >> token) {
            _vec.push_back(static_cast<int>(std::strtol(token.c_str(), NULL, 10)));
    }
    }
}

void PmergeMe::_fillDeque(int argc, char **argv){
    _deq.clear();
     for (int i = 1; i < argc; ++i) {
        std::istringstream input(argv[i]);
        std::string token;
        while (input >> token) {
            _deq.push_back(static_cast<int>(std::strtol(token.c_str(), NULL, 10)));
        }
    }
}

double PmergeMe::_getTimeofOperation(const struct timeval &start, const struct timeval &end) const {
    return static_cast<double>(end.tv_sec - start.tv_sec) * 1000000.0
		 + static_cast<double>(end.tv_usec - start.tv_usec);
}

int PmergeMe::_jacobsthal(int n) const {
    int a = 1;
	int b = 3;
	for (int i = 2; i <= n; ++i){
		int temp = b;
		b = b + 2 * a;
		a = temp;
	}
	return a;
}

void	PmergeMe::_swapPairVector(std::vector<int> &vec, int index, int pairSize){
	int start1 = index * pairSize;
	int start2 = (index + 1) * pairSize;
	for (int i = 0; i < pairSize; ++i) {
		std::swap(vec[start1 + i], vec[start2 + i]);
	}
}

void	PmergeMe::_insertPendVector(std::vector<int> &vec, std::vector<int> &main,
									std::vector<int> &pend, int pairSize, bool isOdd) {
		VectorPairComp comp(vec, pairSize);

		int prevJacob = _jacobsthal(1);
		int numbersInserted = 0;

		for (int k = 2 ; ; ++k) {

			int currJacob = _jacobsthal(k);
			int diff = currJacob - prevJacob;

			if (diff > static_cast<int>(pend.size()))
				break;

			int boundaryHits = 0;
			int pendIndex = diff - 1;

			for (int j = 0; j < diff; ++j){

				int searchLimit  = currJacob + numbersInserted - boundaryHits;

				if (searchLimit > static_cast<int>(main.size()))
					searchLimit = main.size();
					
				std::vector<int>::iterator pos = std::upper_bound(main.begin(), main.begin() + searchLimit, pend[pendIndex], comp);
				
				if (pos - main.begin() == searchLimit)
					boundaryHits++;
				
				main.insert(pos, pend[pendIndex]);
				pendIndex--;
			}
			
			pend.erase(pend.begin(), pend.begin() + diff);
			prevJacob = currJacob;
			numbersInserted += diff;
		}
		for (int i = static_cast<int>(pend.size()) - 1; i >= 0; --i){
			
			int searchLimit = static_cast<int>(main.size()) - static_cast<int>(pend.size()) + i + (isOdd ? 1 : 0);
			
			if (searchLimit > static_cast<int>(main.size()))
				searchLimit = static_cast<int>(main.size());
			
			std::vector<int>::iterator pos = std::upper_bound(main.begin(), main.begin() + searchLimit, pend[i], comp);
			main.insert(pos, pend[i]);
		}
}

void	PmergeMe::_fordJohnsonVector(std::vector<int> &vec, int pairSize){
	
	int pairCount = static_cast<int>(vec.size()) / pairSize;
	
	if (pairCount < 2)
		return;
	
	bool isOdd = (pairCount % 2 == 1);
	int workPairs = pairCount - (isOdd ? 1 : 0);

	for (int i = 0; i < workPairs; i += 2){
		int leftVal = vec[i * pairSize + pairSize -1];
		int rightVal = vec[(i + 1) * pairSize + pairSize - 1];
		if (rightVal < leftVal)
			_swapPairVector(vec, i, pairSize);
	}

	_fordJohnsonVector(vec, pairSize * 2);

	std::vector<int> main;
	std::vector<int> pend;
	main.reserve(pairCount);
	pend.reserve(pairCount);

	main.push_back(0);
	main.push_back(1);
	
	for (int i = 2; i < workPairs; ++i){
		(i % 2 == 0 ? pend : main).push_back(i);
	}
	if (isOdd)
		pend.push_back(pairCount - 1);
	
	_insertPendVector(vec, main, pend, pairSize, isOdd);
	
	std::vector<int> temp;
	temp.reserve(vec.size());
	
	for (size_t i = 0; i < main.size(); ++i){
		size_t start = static_cast<size_t>(main[i]) * pairSize;
		size_t end = std::min(start + pairSize, vec.size());
		for (size_t index = start; index < end; ++index){
			temp.push_back(vec[index]);
		}
	}
	
	for (size_t index = temp.size(); index < vec.size(); ++index){
		temp.push_back(vec[index]);
	}
	vec.assign(temp.begin(), temp.end());
}

void PmergeMe::_swapPairDeque(std::deque<int> &deq, int index, int pairSize) {
	
	int start1 = index * pairSize;
	int start2 = (index + 1) * pairSize;
	
	for (int i = 0; i < pairSize; ++i)
		std::swap(deq[start1 + i], deq[start2 + i]);
}

void PmergeMe::_insertPendDeque(std::deque<int> &deq, std::deque<int> &main,
								std::deque<int> &pend, int pairSize, bool isOdd) {
	
									DequePairComp comp(deq, pairSize);
	int prevJacob = _jacobsthal(1);
	int numbersInserted = 0;

	for (int k = 2; ; ++k) {
		
		int currJacob = _jacobsthal(k);
		int diff = currJacob - prevJacob;
		
		if (diff > static_cast<int>(pend.size()))
			break;
		
		int boundaryHits = 0;
		int pendIndex = diff - 1;
		
		for (int j = 0; j < diff; ++j) {
			int searchLimit = currJacob + numbersInserted - boundaryHits;
			if (searchLimit > static_cast<int>(main.size()))
				searchLimit = static_cast<int>(main.size());

			std::deque<int>::iterator pos = std::upper_bound(
				main.begin(), main.begin() + searchLimit, pend[pendIndex], comp);
			
				if (pos - main.begin() == searchLimit)
				boundaryHits++;
			main.insert(pos, pend[pendIndex]);
			pendIndex--;
		}
		pend.erase(pend.begin(), pend.begin() + diff);
		prevJacob = currJacob;
		numbersInserted += diff;
	}

	for (int i = static_cast<int>(pend.size()) - 1; i >= 0; --i) {
		int searchLimit = static_cast<int>(main.size()) - static_cast<int>(pend.size()) + i + (isOdd ? 1 : 0);
		if (searchLimit > static_cast<int>(main.size()))
			searchLimit = static_cast<int>(main.size());

		std::deque<int>::iterator pos = std::upper_bound(
			main.begin(), main.begin() + searchLimit, pend[i], comp);
		main.insert(pos, pend[i]);
	}
}

void PmergeMe::_fordJohnsonDeque(std::deque<int> &deq, int pairSize) {
	int pairCount = static_cast<int>(deq.size()) / pairSize;
	if (pairCount < 2)
		return;

	bool isOdd = (pairCount % 2 == 1);
	int workPairs = pairCount - (isOdd ? 1 : 0);

	for (int i = 0; i < workPairs; i += 2) {
		int leftVal = deq[i * pairSize + pairSize - 1];
		int rightVal = deq[(i + 1) * pairSize + pairSize - 1];
		if (rightVal < leftVal)
			_swapPairDeque(deq, i, pairSize);
	}

	_fordJohnsonDeque(deq, pairSize * 2);

	std::deque<int> main;
	std::deque<int> pend;

	main.push_back(0);
	main.push_back(1);
	for (int i = 2; i < workPairs; ++i)
		(i % 2 == 0 ? pend : main).push_back(i);
	if (isOdd)
	{
		pend.push_back(pairCount - 1);
	}

	_insertPendDeque(deq, main, pend, pairSize, isOdd);

	std::deque<int> temp;
	for (size_t i = 0; i < main.size(); ++i) {
		size_t start = static_cast<size_t>(main[i]) * pairSize;
		size_t end = std::min(start + pairSize, deq.size());
		for (size_t index = start; index < end; ++index)
		{
			temp.push_back(deq[index]);
		}
	}
	for (size_t index = temp.size(); index < deq.size(); ++index)
	{
		temp.push_back(deq[index]);
	}

	deq.assign(temp.begin(), temp.end());
}

void PmergeMe::run(int ac, char **av){
	_validateInput(ac, av);

	std::cout << "Before: ";
	for (int i = 1; i < ac; ++i) {
		std::istringstream iss(av[i]);
		std::string token;
		while (iss >> token)
			std::cout << token << " ";
	}
	std::cout << std::endl;

	struct timeval vecStart, vecEnd;
	gettimeofday(&vecStart, NULL);
	_fillVector(ac, av);
	_fordJohnsonVector(_vec, 1);
	gettimeofday(&vecEnd, NULL);

	struct timeval deqStart, deqEnd;
	gettimeofday(&deqStart, NULL);
	_fillDeque(ac, av);
	_fordJohnsonDeque(_deq, 1);
	gettimeofday(&deqEnd, NULL);

	std::cout << "After: ";
	for (size_t i = 0; i < _vec.size(); ++i)
		std::cout << _vec[i] << " ";
	std::cout << std::endl;

	std::cout <<std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << _vec.size() << " elements with std::vector : "
			  << _getTimeofOperation(vecStart, vecEnd) << " us" << std::endl;
	std::cout << "Time to process a range of " << _deq.size() << " elements with std::deque  : "
			  << _getTimeofOperation(deqStart, deqEnd) << " us" << std::endl;
}

const char*	PmergeMe::InvalidArgument::what() const throw(){
	return "Error: Invalid input";
};
