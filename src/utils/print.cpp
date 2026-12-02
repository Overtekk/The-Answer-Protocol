/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 12:16:02 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/01 15:37:39 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <iostream>

# include "utils/colored_text.h"


// Print an error message to cerr
void print_error(const std::string& error_msg) {
	std::cerr << RED << "[ERROR]: " << error_msg << RESET << "\n";
}


// Print a success message
void print_success(const std::string& msg) {
	std::cout << GRN << msg << RESET << "\n";
}


// Print a warning message to cerr
void print_warning(const std::string& warning_msg) {
	std::cerr << YEL << "[WARNING]: " << warning_msg << RESET << "\n";
}
