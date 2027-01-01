/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CommandHandler.hpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 10:38:54 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:04:23 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <memory>
# include <string>
# include <unordered_map>
# include <tuple>
# include <vector>

# include "config/Enums.hpp"
# include "server/TCPEnumsType.hpp"


class GasterManager;
class TCPSession;
class TCPEvent;


struct ChatMessages {
	std::vector<std::string>	player_list;
	std::string					message;
};


class CommandHandler {
	private :
		GasterManager&				_manager;
		TCPEvent&					_evt_handler;

		std::vector<ChatMessages>	_chat_messages;

		// PARSING
		std::string								clean_line(const std::string& raw_line);
		std::tuple<std::string, std::string>	extract_command_and_args(std::string& raw_cmd);
		std::string								pop_last_word(std::string& text);
		int										parse_quantity(const std::string& text, int max_value);

		bool	parseHandshakeCommand(const std::string& cmd_str, HandshakeCommand& cmd);
		bool	parseGameCommand(const std::string& cmd_str, GameCommand& cmd);
		bool	parseCombatCommand(const std::string& cmd_str, CombatCommand& cmd);
		bool	parseMinigameMove(const std::string& cmd_str, Direction& direction);
		bool	parseShopCommand(const std::string& cmd_str, ShopCommand& cmd);
		bool	parseUsernameLoggingCommand(const std::string& cmd_str, UsernameLoggingCommand& cmd);

		// GET COMMAND TYPE
		void	handleHandshake(TCPSession& session, const std::string& raw_line);
		void	handleGameCommand(TCPSession& session, const std::string& raw_line);
		void	handleCombatCommand(TCPSession& session, const std::string& raw_line);
		void	handleShopCommand(TCPSession& session, const std::string& raw_line);
		void	handleUsernameLoggingCommand(TCPSession& session, const std::string& raw_line);

		// COMMANDS
		// unknown
		void	commandUnknown(TCPSession& session, std::string& command);
		// handshake
		void	commandConnect(TCPSession& session, std::string& argument);
		void	commandQuit(TCPSession& session, std::string& argument);
		void	commandHelpHandShake(TCPSession& session, std::string& argument);
		// games
		void	commandWho(TCPSession& session, std::string& argument);
		void	commandLook(TCPSession& session, std::string& argument);
		void	commandMove(TCPSession& session, std::string& argument);
		void	commandTake(TCPSession& session, std::string& argument);
		void	commandDrop(TCPSession& session, std::string& argument);
		void	commandInventory(TCPSession& session, std::string& argument);
		void	commandQuests(TCPSession& session, std::string& argument);
		void	commandChat(TCPSession& session, std::string& argument, ChatScope scope);
		void	commandGroupCreate(TCPSession& session, std::string& argument);
		void	commandGroupInvite(TCPSession& session, std::string& argument);
		void	commandGroupJoin(TCPSession& session, std::string& argument);
		void	commandGroupLeave(TCPSession& session, std::string& argument);
		void	commandGroupInfo(TCPSession& session, std::string& argument);
		void	commandTalk(TCPSession& session, std::string& argument);
		void	commandAttack(TCPSession& session, std::string& argument);
		void	commandStatus(TCPSession& session, std::string& argument, bool details = false);
		void	commandQuest(TCPSession& session, std::string& argument);
		void	commandUseItem(TCPSession& session, std::string& argument);
		void	commandQuestInfo(TCPSession& session, std::string& argument);
		void	commandEquip(TCPSession& session, std::string& argument);
		void	commandItemStat(TCPSession& session, std::string& argument);
		void	commandHelpGame(TCPSession& session, std::string& argument);

		void	commandGUIShowMoney(TCPSession& session, std::string& argument);
		void	commandGUIMinigamePause(TCPSession& session, std::string& argument);
		// combats
		void	commandCombatAttack(TCPSession& session, std::string& argument);
		void	commandCombatCheck(TCPSession& session, std::string& argument);
		void	commandCombatAct(TCPSession& session, std::string& argument);
		void	commandCombatItem(TCPSession& session, std::string& argument);
		void	commandCombatSpare(TCPSession& session, std::string& argument);
		void	commandCombatFlee(TCPSession& session, std::string& argument);
		void	commandCombatStatus(TCPSession& session, std::string& argument);
		void	commandHelpCombat(TCPSession& session, std::string& argument);
		// shop
		void	commandShopItems(TCPSession& session, std::string& argument);
		void	commandShopBuy(TCPSession& session, std::string& argument);
		void	commandShopQuit(TCPSession& session, std::string& argument);
		void	commandShopHelp(TCPSession& session, std::string& argument);
		// username logging
		void	commandLoggingUsernameChange(TCPSession& session, std::string& argument);
		void	commandLoggingUsernameKeep(TCPSession& session, std::string& argument);
		void	commandLoggingUsernameErase(TCPSession& session, std::string& argument);
		void	commandHelpLogging(TCPSession& session, std::string& argument);

		// MANAGEMENTS
		bool	manageCombatTurn(TCPSession& session);
		void	manageCombatResult(TCPSession& session, CombatStatus& result, std::string& argument, const std::string& rewards);
		void	manageCombatFinish(TCPSession& session);

		// SEND ERROR
		void	sendErrorToUser(TCPSession& session, ReturnState return_error);

	public :
		// --- CONSTRUCTOR ---
		explicit CommandHandler(GasterManager& manager, TCPEvent& evt_handler);
		// --- DESTRUCTOR ---
		~CommandHandler() = default;

		void	processCommand(TCPSession& session, const std::string& raw_line);
		void	processAdminCommand(const std::string& cmd, std::unordered_map<int, std::unique_ptr<TCPSession>>& sessions);
		void	clearDisconnectedPlayer(TCPSession& session);
		void	updateCombats(std::unordered_map<int, std::unique_ptr<TCPSession>>& sessions);
		void	sendMessages(std::unordered_map<int, std::unique_ptr<TCPSession>>& sessions);
};
