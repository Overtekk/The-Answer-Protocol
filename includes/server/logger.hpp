/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 15:43:33 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/01 17:01:53 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>

# include "server/TCPSession.hpp"


void	print_server_log_message(TCPSession& session, const std::string& msg);
void	print_server_log_warning(TCPSession& session, const std::string& msg);
void	print_server_log_error(TCPSession& session, const std::string& msg);

// Log what the server sends to a client: "[Server > kris] OK ...". Level WARN if it's an error ("ERR ..."), INFO otherwise.
void	print_server_log_response(TCPSession& session, const std::string& response);
