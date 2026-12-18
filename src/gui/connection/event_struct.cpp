/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event_struct.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 09:59:43 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/18 15:55:12 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "gui/connection/event_struct.h"
# include "server/TCPEnumsType.hpp"
# include "utils/utils.h"
# include <regex>
# include <string>
# include <utility>
# include <vector>


EventData	parse_event(std::string &line) {
    static const std::vector<std::pair<std::regex, EventType>> table {
        {std::regex(event_to_string(EventType::SPAWN) + R"(: (\S+) joined the game)"), EventType::SPAWN}, // tested work fine
        {std::regex(event_to_string(EventType::QUIT) + R"(: (\S+) left to another universe)"), EventType::QUIT}, // tested work fine
        {std::regex(event_to_string(EventType::ROOM_ENTER) + R"(: (\S+) entered (\S+))"), EventType::ROOM_ENTER}, // tested work fine
        {std::regex(event_to_string(EventType::ROOM_LEAVE) + R"(: (\S+) left (\S+))"), EventType::ROOM_LEAVE}, // tested work fine
        {std::regex(event_to_string(EventType::GROUP_INVITE) + R"(: (\S+) has received an invite to join your group by (\S+))"), EventType::GROUP_INVITE}, // tested work fine
        {std::regex(R"((\w+) )" + event_to_string(EventType::CHAT) + R"( <(\S+)> (.*))"), EventType::CHAT}, // tested work fine
        {std::regex(event_to_string(EventType::GROUP_JOIN) + R"(: (\S+) has joined the group)"), EventType::GROUP_JOIN}, // not tested
        {std::regex(event_to_string(EventType::GROUP_LEAVE) + R"(: (\S+) has left the group)"), EventType::GROUP_LEAVE}, // not tested
        {std::regex(event_to_string(EventType::STATS) + R"( players=(\d+))"), EventType::STATS}, // tested work fine
        {std::regex(event_to_string(EventType::TAKE_ITEM) + R"(: (\S+) took item (\S+) \("type" (\w+)\))"), EventType::TAKE_ITEM}, // tested work fine
        {std::regex(event_to_string(EventType::DROP_ITEM) + R"(: (\S+) dropped item (\S+) \("type" (\w+)\))"), EventType::DROP_ITEM}, // tested work fine
        {std::regex(event_to_string(EventType::START_COMBAT) + R"(: (\S+) started a fight)"), EventType::START_COMBAT}, // tested work fine
        {std::regex(event_to_string(EventType::FINISH_COMBAT) + R"(: (\S+) finished fighting)"), EventType::FINISH_COMBAT}, // tested work fine
        {std::regex(event_to_string(EventType::DEATH) + R"(: (\S+) died)"), EventType::DEATH}, // not tested
        {std::regex(event_to_string(EventType::GIVE_ITEM) + R"(: you received (\d+)x (\S+))"), EventType::GIVE_ITEM}, // not tested
    };

	// Remove EVT ans strip the string
    line.erase(0, 3);
    line.erase(0, line.find_first_not_of(" \t"));
    line.erase(line.find_last_not_of(" \t\r") + 1);

    for (auto &[reg, type] : table) {
        std::smatch match_result;

        if (std::regex_match(line, match_result, reg) == true) {
            EventData	result{.type = type, .raw = line, .data = {}};
            for (size_t i = 0; i < match_result.size(); i++) {
                result.data.push_back(std::string(match_result[i]));
            }
			return (result);
        }
    }
	return (EventData{.type = EventType::UNKNOWN, .raw = line, .data = {}});
}