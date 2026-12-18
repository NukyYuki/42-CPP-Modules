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

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <exception>
#include <algorithm>
#include <vector>
#include <deque>
#include <cstdlib>
#include <climits>
#include <cctype>
#include <sys/time.h>


class PmergeMe {
    private:
        struct VectorPairComp{
            const std::vector<int> &container;
            int pairSize;
            VectorPairComp(const std::vector<int> &c, int size);
            bool operator()(int IndexA, int IndexB) const;
        };
        struct DequePairComp{
            const std::deque<int> &container;
            int pairSize;
            DequePairComp(const std::deque<int> &c, int size);
            bool operator()(int IndexA, int IndexB) const;
        };

        std::vector<int> _vec;
		std::deque<int> _deq;
        void	_validateInput(int argc, char **argv) const;
	    void	_fillVector(int argc, char **argv);
	    void	_fillDeque(int argc, char **argv);
	    double	_getTimeofOperation(const struct timeval &start, const struct timeval &end) const;
	    int		_jacobsthal(int n) const;


	    // Vector-specific Ford-Johnson methods
	    void	_swapPairVector(std::vector<int> &vec, int index, int pairSize);
	    void	_insertPendVector(std::vector<int> &vec, std::vector<int> &main,
	    			std::vector<int> &pend, int pairSize, bool isOdd);
	    void	_fordJohnsonVector(std::vector<int> &vec, int pairSize);
        
	    // Deque-specific Ford-Johnson methods
	    void	_swapPairDeque(std::deque<int> &deq, int index, int pairSize);
	    void	_insertPendDeque(std::deque<int> &deq, std::deque<int> &main,
	    			std::deque<int> &pend, int pairSize, bool isOdd);
	    void	_fordJohnsonDeque(std::deque<int> &deq, int pairSize);


    public:
        PmergeMe();
        ~PmergeMe();
        PmergeMe(const PmergeMe &other);
        PmergeMe &operator=(const PmergeMe &other);

        void	run(int argc, char **argv);

	    class InvalidArgument : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};
};

#endif