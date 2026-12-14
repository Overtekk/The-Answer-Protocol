/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands_shop.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:03:26 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 10:04:11 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <tuple>

# include "server/CommandHandler.hpp"
# include "server/TCPEnumsType.hpp"
# include "server/TCPSession.hpp"
# include "server/Logger.hpp"
# include "server/manager/GasterManager.hpp"
# include "protocol/TCPError.hpp"
# include "config/config_messages.h"
# include "config/Enums.hpp"
# include "utils/utils.h"


void	CommandHandler::commandShopItems(TCPSession &session, std::string &argument) {
	std::ignore = argument;

	session.add_msg_to_buffer(getTCP_OK_operation(_manager.getShopItemsList(session.getUsername())));
	session.add_msg_to_buffer(getTCP_OK_operation("Your $: " + _manager.getPlayerMoney(session.getUsername())));
	return;
}


void	CommandHandler::commandShopBuy(TCPSession &session, std::string &argument) {
	lower_the_string(argument);

	if (argument.empty()) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::MISSING_ITEM));
		return;
	}

	ReturnState result = _manager.buyItem(session.getUsername(), argument);

	if (result == ReturnState::VALID) {
		session.add_msg_to_buffer(getTCP_OK_operation(_manager.getBuyOKmessage(session.getUsername())));
		return;
	}

	else if (result == ReturnState::NO_MONEY) {
		session.add_msg_to_buffer(getTCP_OK_operation(_manager.getBuyNOmessage(session.getUsername())));
		return;
	}

	else
		sendErrorToUser(session, result);

	return;
}


void	CommandHandler::commandShopQuit(TCPSession &session, std::string &argument) {
	std::ignore = argument;

	session.add_msg_to_buffer(getTCP_OK_operation(_manager.leaveShop(session.getUsername())));
	session.add_msg_to_buffer(getTCP_OK_operation(logLeaveShop));
	session.setSubSessionState(SubSessionState::MOVING);
	print_server_log_message(session, SuccessPlayerLeavedShop(session.getUsername()));
	return;
}


void	CommandHandler::commandShopHelp(TCPSession &session, std::string &argument) {
	// No argument: show the general list
	if (argument.empty()) {
		session.add_msg_to_buffer(getTCP_OK_operation(okHelpShopCommmand));
		return;
	}

	captalize_the_string(argument);

	// Unknown command: show the general list
	ShopCommand	help_cmd;
	if (!parseShopCommand(argument, help_cmd)) {
		session.add_msg_to_buffer(getTCP_OK_operation(okHelpShopCommmand));
		return;
	}

	switch (help_cmd) {
		case ShopCommand::ITEMS:		session.add_msg_to_buffer(getTCP_OK_operation(helpShopItemsCommand));	break;
		case ShopCommand::ITEM_INFO:	session.add_msg_to_buffer(getTCP_OK_operation(helpInfoItemCommand));	break;
		case ShopCommand::INVENTORY:	session.add_msg_to_buffer(getTCP_OK_operation(helpInventoryCommand));	break;
		case ShopCommand::BUY:			session.add_msg_to_buffer(getTCP_OK_operation(helpShopBuyCommand));		break;
		case ShopCommand::QUIT:			session.add_msg_to_buffer(getTCP_OK_operation(helpShopQuitCommand));	break;
		case ShopCommand::HELP:			session.add_msg_to_buffer(getTCP_OK_operation(helpHelpCommand));		break;
	}
	return;
}
