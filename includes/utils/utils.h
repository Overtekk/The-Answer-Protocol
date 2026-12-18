/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 12:14:57 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/16 16:08:14 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>
# include <queue>

# include "config/Enums.hpp"
# include "server/TCPEnumsType.hpp"


# include <string>


 // === HELPER ===
# define pass (void)0


// === LOGS PRINT (used by clients) ===
void	print_error(const std::string& error_msg);
void	print_success(const std::string& msg);
void	print_warning(const std::string& warning_msg);


// === LOGS PRINT (used by server) ===
bool	log_init();

void	print_log(const std::string& source, const std::string& msg);
void	print_log_warn(const std::string& source, const std::string& msg);
void	print_log_error(const std::string& source, const std::string& msg);


// === ENUM CONVERT ===
// Convert Enum > String
std::string	direction_to_string(Direction dir);
std::string	enemy_type_to_string(EnemyType type);
std::string	item_type_to_string(ItemType type);
std::string quest_state_to_string(QuestState state);
std::string	event_to_string(EventType event);
// Convert String > Enum
Direction direction_str_to_enum(const std::string& direction_str);


// === RANDOM ===
int	generate_value_random_between(int min, int max);


// === STRING ===
void	lower_the_string(std::string& text);
void	captalize_the_string(std::string& text);


// === Extract a element from a queue, pop it and return the value ===
template <typename T>
T pop_front(std::queue<T>& q) {
    T val = std::move(q.front());
    q.pop();
    return val;
}

