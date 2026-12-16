/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   TCPSession.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 13:39:18 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/16 14:01:09 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <vector>
# include <cstdint>
# include <deque>
# include <chrono>

# include "server/TCPSocket.hpp"
# include "server/TCPEnumsType.hpp"


// * Listen to a socket and respond. *
class TCPSession {
	private :
		TCPSocket	_socket;
		// Network information
		std::string	_ip;
		std::uint16_t	_port;

		// Protocol status
		SessionState	_state = SessionState::CONNECTED;
		SubSessionState	_sub_state = SubSessionState::MOVING;

		// Data buffers
		std::string			_read_buffer;
		std::string			_out_buffer;

		// Client ID
		std::string	_tmp_username = "";	// temp name used when in logging stage
		std::string	_username = "";		// username of the client

		// Flood
		std::deque<std::chrono::steady_clock::time_point>	_times_point;
		int													_warn = 0;

	public :
		// --- CONSTRUCTOR ---
		TCPSession(TCPSocket&& socket, const std::string& ip, std::uint16_t port);
		// --- DESTRUCTOR ---
		virtual ~TCPSession() = default;
		// prevent copy of the instance
		TCPSession(const TCPSession&) = delete;
		TCPSession& operator=(const TCPSession&) = delete;

		// --- GETTER ---
		std::string			getIP() const;
		std::uint16_t		getPort() const;
		int					getSocketDescriptor() const;
		SessionState		getSessionState() const;
		SubSessionState		getSubSessionState() const;
		std::string			getUsername() const;
		std::string			getTmpUsername() const;
		// --- SETTER ---
		void			setSessionState(SessionState new_state);
		void			setSubSessionState(SubSessionState new_state);
		void			setUsername(const std::string& username);
		void			setTmpUsername(const std::string& username);

		// --- NETWORK READER ---
		OperationState				readData();
		std::vector<std::string>	extractCompleteLines();
		void						add_msg_to_buffer(const std::string& msg, bool log = true);
		bool						hasDataToSend() const;
		OperationState				sendPendingData();
		bool						isFlooding();
};
