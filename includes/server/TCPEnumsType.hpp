/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   TCPEnumsType.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 10:33:07 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:04:25 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

// === SERVER ONLY ===
// CONNECTED: connected to the server.
// AUTHENTICATED: connected to the game (have username).
// CLOSING: asking to quit.
enum class SessionState { CONNECTED, LOGGING, AUTHENTICATED, CLOSING };
enum class SubSessionState { MOVING, IN_COMBAT, IN_SHOP };
enum class OperationState { SUCCESS, WAITING, DECONNEXION, ERROR, NETWORK_ERROR };

enum class ChatScope { GLOBAL, LOCAL, GROUP };
enum class GroupEventType { INVITE, JOIN, LEAVE };


// === COMMANDHANDLER ===
enum class HandshakeCommand {
	CONNECT,
	QUIT,
	HELP
};

enum class GameCommand {
	LOOK,
	MOVE,
	QUIT,
	CHAT_GLOBAL,
	CHAT_ROOM,
	CHAT_GROUP,
	WHO,
	GROUP_CREATE,
	GROUP_INVITE,
	GROUP_JOIN,
	GROUP_LEAVE,
	GROUP_INFO,
	USE_ITEM,
	TAKE,
	DROP,
	INVENTORY,
	TALK,
	ATTACK,
	STATUS,
	QUEST,
	QUESTS,
	EQUIP,
	SHOWMYMONEYPLS,
	MINIGAME_PAUSE,
	ITEM_INFO,
	HELP,
};

enum class CombatCommand {
	ATTACK,
	ACT,
	ITEM,
	SPARE,
	FLEE,
	STATUS,
	HELP,
};

enum class ShopCommand {
	ITEMS,
	ITEM_INFO,
	INVENTORY,
	BUY,
	QUIT,
	HELP
};

enum class UsernameLoggingCommand {
	DELETE,
	KEEP,
	CHANGE,
	QUIT,
	HELP
};

enum class EventType {
	SPAWN,
	QUIT,
	ROOM_ENTER,
	ROOM_LEAVE,
	GROUP_INVITE,
	CHAT,
	GROUP_JOIN,
	GROUP_LEAVE,
	STATS,
	TAKE_ITEM,
	DROP_ITEM,
	START_COMBAT,
	FINISH_COMBAT,
	DEATH,
	GIVE_ITEM,
	UNKNOWN
};
