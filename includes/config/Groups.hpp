/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Groups.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 11:00:32 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/15 10:52:24 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <vector>
# include <string>


class Player;


struct Groups {
	std::string				name;
	Player*					leader = nullptr;
	std::vector<Player*>	members;
	std::vector<Player*>	invitation;
};
