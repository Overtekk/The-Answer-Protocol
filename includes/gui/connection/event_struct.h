/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event_struct.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 09:49:02 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/18 10:37:55 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include "server/TCPEnumsType.hpp"
# include <string>
# include <vector>

struct EventData {
    EventType					type;
    const std::string			raw;
    std::vector<std::string>	data;
};


EventData	parse_event(std::string &line);