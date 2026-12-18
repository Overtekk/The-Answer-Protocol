/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerLink.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 13:48:34 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/18 11:19:03 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include <algorithm>
# include <deque>
# include <poll.h>
# include <csignal>
# include <string>
# include <queue>
# include <unordered_map>
# include <vector>

# include "server/TCPSocket.hpp"
# include "protocol/TCPError.hpp"
# include "server/TCPEnumsType.hpp"
# include "gui/connection/event_struct.h"

enum class Commande {
	CONNECT,
	LOOK,
	MOVE,
	TAKE,
	INVENTORY,
	DROP,
	USE_ITEM,
	QUIT
};


class ServerLink
{
    private:
        int						_fd;
		TCPSocket				_sock;
		bool					_connected;
		std::string				_buffer;
		static constexpr int	RECIVE_SIZE = 1024;

		// extract the first line of the lines reply
		const std::string				_extractLine();

		// Return a list of TCPErrorCode based on the given command
		const std::vector<TCPErrorCode>	_getCommandErrors(const Commande &command);

	public:
		std::deque<Commande>									commande_log;
		std::queue<std::string>									lines;
		std::unordered_map<EventType, std::deque<EventData>>	events;
		bool													debug;

        ServerLink(int argc, char** argv, bool debug = false);
        ~ServerLink();

		// recive all data sent by the server
		void 							recive();

	//=========================================================================
	//=============================   EVENT  ==================================
	//=========================================================================

	bool							hasEvent(EventType type);

	void							addEvent(std::string line);

	std::vector<EventData*>			getEvent(EventType type);

	void							clearEvents();

	//=========================================================================
	//=============================   SEND   ==================================
	//=========================================================================

	// send a specific commande manually
	// \n is automatically added
	void							send_commande(const std::string &commande, Commande type);

	//=========================================================================
	//=============================   GET   ===================================
	//=========================================================================

	// send any type of command on the first call and retrun the reply when it arrive.
	// in the meantime, it returns an empty string
	template <typename... Args_type>
	const std::string	getSend(const Commande &command, Args_type&... args) {
		std::string line;
		std::string space = " ";

		// if commad was already sent we will wait the next call
		if (std::count(commande_log.begin(), commande_log.end(), command) <= 0) {
			line = (commandToString(command) + ... + (space + args)); // fold expression, apply a binary operation on all arguments of the variadic arg
			send_commande(line, command);
		}

		return (getReply(command));
	}

	// Return the right server reply based on who sended the command first
	const std::string				getReply(const Commande &command);

	// Connect user with user_name as its name, return true when connected
	bool							connect(const std::string &user_name, bool keep = true);

	// send LOOK command on the first call and retrun the reply when it arrive.
	// in the meantime, it returns an empty string
	const std::string				look();

	// send MOVE command on the first call and retrun the reply when it arrive.
	// in the meantime, it returns an empty string
	const std::string				move(const std::string &direction);

	// send TAKE command on the first call and retrun the reply when it arrive.
	// in the meantime, it returns an empty string
	const std::string				take(const std::string &item_id);

	// send INVENTOY command on the first call and retrun the reply when it arrive.
	// in the meantime, it returns an empty string
	const std::string				inventory();

	// send DROP command on the first call and retrun the reply when it arrive.
	// in the meantime, it returns an empty string
	const std::string				drop(const std::string &item_id);

	// send USE command on the first call and retrun the reply when it arrive.
	// in the meantime, it returns an empty string
	const std::string				useItem(const std::string &item_id);

	// Return true if the client is connected
	bool							isConnected() const;

	// Convert a Command obj to a string
	const std::string				commandToString(const Commande &command);

	bool							isError(const std::string reply, const Commande &command);
};
