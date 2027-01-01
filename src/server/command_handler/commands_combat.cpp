/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands_combat.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 09:40:55 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:00:55 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>
# include <tuple>

# include "server/CommandHandler.hpp"
# include "server/TCPEnumsType.hpp"
# include "server/TCPSession.hpp"
# include "server/TCPEvent.hpp"
# include "server/manager/GasterManager.hpp"
# include "protocol/TCPError.hpp"
# include "config/config_messages.h"
# include "config/Enums.hpp"
# include "utils/utils.h"


// ============================================================================
// ======================       MANAGEMENTS      ==============================
// ============================================================================
bool	CommandHandler::manageCombatTurn(TCPSession& session) {
	if (_manager.getCombatWhoTurn(session.getUsername()) == CombatTurn::NONE) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::NOT_IN_COMBAT));
		return false;
	}

	if (_manager.getCombatWhoTurn(session.getUsername()) == CombatTurn::PLAYER)
		return true;

	session.add_msg_to_buffer(getTCP_error(TCPErrorCode::NOT_YOUR_TURN));
	return false;
}


void	CommandHandler::manageCombatResult(TCPSession &session, CombatStatus& result, std::string& argument, const std::string& rewards) {
	if (result == CombatStatus::PLAYER_LOSE) {
		session.add_msg_to_buffer(getTCP_OK_operation(ACT_COMBAT_LOSE));
		_evt_handler.tcpDeathEvent(session);
		session.setSubSessionState(SubSessionState::MOVING);
		return;
	}
	else if (result == CombatStatus::ENTITY_LOSE) {
		session.add_msg_to_buffer(getTCP_OK_operation(ACT_COMBAT_WON));
		_evt_handler.tcpCombatEvent(session, false);

		if (!rewards.empty())
			session.add_msg_to_buffer(getTCP_OK_operation(rewards));

		session.setSubSessionState(SubSessionState::MOVING);
		return;
	}
	commandCombatStatus(session, argument);
	session.add_msg_to_buffer(getTCP_OK_operation(_manager.changeCombatWhoTurn(session.getUsername(), CombatTurn::ENTITY)));
	return;
}


void	CommandHandler::manageCombatFinish(TCPSession &session) {
	_manager.finishCombat(session.getUsername());
	_evt_handler.tcpCombatEvent(session, false);
	session.setSubSessionState(SubSessionState::MOVING);
}


// ============================================================================
// ======================         COMMANDS      ===============================
// ============================================================================
void	CommandHandler::commandCombatAttack(TCPSession &session, std::string& argument) {
	std::ignore = argument;

	session.add_msg_to_buffer(getTCP_OK_operation( _manager.combatPlayerAttack(session.getUsername())));
	std::string rewards;
	std::string killed;

	CombatStatus result = _manager.checkCombatStatus(session.getUsername(), rewards, killed);
	if (!killed.empty())
		session.add_msg_to_buffer(getTCP_OK_operation(killed));

	manageCombatResult(session, result, argument, rewards);
	return;
}


void	CommandHandler::commandCombatFlee(TCPSession &session, std::string& argument) {
	std::ignore = argument;

	// some bosses can't be fled (the player keeps his turn)
	if (!_manager.canFlee(session.getUsername())) {
		session.add_msg_to_buffer(getTCP_OK_operation(ACT_CANT_FLEE));
		return;
	}

	bool result = _manager.tryFlee(session.getUsername());
	if (result) {
		session.add_msg_to_buffer(getTCP_OK_operation(ACT_SUCCESS_FLEE));
		manageCombatFinish(session);
		return;
	}

	session.add_msg_to_buffer(getTCP_OK_operation(ACT_FAILED_FLEE));
	session.add_msg_to_buffer(getTCP_OK_operation(_manager.changeCombatWhoTurn(session.getUsername(), CombatTurn::ENTITY)));
	return;
}


void	CommandHandler::commandCombatAct(TCPSession &session, std::string& argument) {
	lower_the_string(argument);

	ActReturn result = _manager.combatAct(session.getUsername(), argument);
	session.add_msg_to_buffer(getTCP_OK_operation(result.message));

	// the act ended the combat (ex: the crown of K.Round falls)
	if (result.end_combat) {
		std::string rewards;
		if (_manager.trySpare(session.getUsername(), rewards)) {
			session.add_msg_to_buffer(getTCP_OK_operation(ACT_SUCCESS_SPARE));
			if (!rewards.empty())
				session.add_msg_to_buffer(getTCP_OK_operation(rewards));
			manageCombatFinish(session);
			return;
		}
	}

	// in mini game
	if (_manager.isInMinigame(session.getUsername())) {
		session.add_msg_to_buffer(getTCP_OK_operation(COMBAT_MINIGAME_START));
		if (_manager.pauseActMinigame(session.getUsername()))
			session.add_msg_to_buffer(getTCP_OK_operation(COMBAT_PRESS_ENTER));
	}

	if (result.next_turn)
		session.add_msg_to_buffer(getTCP_OK_operation(_manager.changeCombatWhoTurn(session.getUsername(), CombatTurn::ENTITY, result.extra_delay)));

	return;
}


void	CommandHandler::commandCombatSpare(TCPSession &session, std::string &argument) {
	std::ignore = argument;

	std::string rewards;
	bool result = _manager.trySpare(session.getUsername(), rewards);
	if (result) {
		session.add_msg_to_buffer(getTCP_OK_operation(ACT_SUCCESS_SPARE));
		if (!rewards.empty())
			session.add_msg_to_buffer(getTCP_OK_operation(rewards));
		manageCombatFinish(session);
		return;
	}

	session.add_msg_to_buffer(getTCP_OK_operation(ACT_FAILED_SPARE));
	session.add_msg_to_buffer(getTCP_OK_operation(_manager.changeCombatWhoTurn(session.getUsername(), CombatTurn::ENTITY)));
	return;
}


void	CommandHandler::commandCombatItem(TCPSession &session, std::string &argument) {
	if (argument.empty()) {
		session.add_msg_to_buffer(getTCP_OK_operation(_manager.getConsumableItemsList(session.getUsername())));
		return;
	}

	const std::string result = _manager.useConsumableItem(session.getUsername(), argument);
	if (result.empty()) {
		session.add_msg_to_buffer(getTCP_error(TCPErrorCode::ITEM_NOT_FOUND));
		return;
	}

	session.add_msg_to_buffer(getTCP_OK_operation(result));
	session.add_msg_to_buffer(getTCP_OK_operation(_manager.changeCombatWhoTurn(session.getUsername(), CombatTurn::ENTITY)));

	return;
}


void	CommandHandler::commandHelpCombat(TCPSession &session, std::string &argument) {
	// No argument: show the general list
	if (argument.empty()) {
		session.add_msg_to_buffer(getTCP_OK_operation(okHelpCombatCommand));
		return;
	}

	captalize_the_string(argument);

	// Unknown command: show the general list
	CombatCommand	help_cmd;
	if (!parseCombatCommand(argument, help_cmd)) {
		session.add_msg_to_buffer(getTCP_OK_operation(okHelpCombatCommand));
		return;
	}

	switch (help_cmd) {
		case CombatCommand::ATTACK:	session.add_msg_to_buffer(getTCP_OK_operation(helpCombatAttackCommand));	break;
		case CombatCommand::ACT:	session.add_msg_to_buffer(getTCP_OK_operation(helpCombatActCommand));		break;
		case CombatCommand::ITEM:	session.add_msg_to_buffer(getTCP_OK_operation(helpCombatItemCommand));		break;
		case CombatCommand::SPARE:	session.add_msg_to_buffer(getTCP_OK_operation(helpCombatSpareCommand));		break;
		case CombatCommand::FLEE:	session.add_msg_to_buffer(getTCP_OK_operation(helpCombatFleeCommand));		break;
		case CombatCommand::STATUS:	session.add_msg_to_buffer(getTCP_OK_operation(helpStatusCommand));			break;
		case CombatCommand::HELP:	session.add_msg_to_buffer(getTCP_OK_operation(helpHelpCommand));			break;
	}
	return;
}



