/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 09:29:51 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 09:30:50 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <cctype>


void	lower_the_string(std::string& text) {
	for (char& c : text)
		c = std::tolower(static_cast<unsigned char>(c));
}


void	captalize_the_string(std::string& text) {
	for (char& c : text)
		c = std::toupper(static_cast<unsigned char>(c));
}
