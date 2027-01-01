/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   TCPError.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/06 14:52:14 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:04:33 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>


enum class TCPErrorCode {
	NAME_IN_USE,				// USERNAME ALREADY USED
	NO_EXIT,					// NO EXIT IN THIS DIRECTION
	NOT_IN_GROUP,				// CLIENT NOT IN A GROUP
	IN_A_GROUP,					// PLAYER IS IN A GROUP
	ALREADY_IN_GROUP,			// CLIENT ALREADY IN A GROUP
	GROUP_NAME_TAKEN,			// A GROUP WITH THIS NAME ALREADY EXISTS
	ITEM_NOT_FOUND,				// ITEM NOT FOUND
	ITEM_NOT_IN_INVENTORY,		// ITEM NOT IN INVENTORY
	NPC_NOT_FOUND,				// NPC NOT FOUND
	NPC_NOT_HOSTILE,			// THIS NPC IS NOT HOSTILE (= not attackable)
	NPC_NOT_SHOP,				// THIS NPC IS NOT SHOP
	NO_QUEST_AVAILABLE,			// NO QUEST AVAILABLE
	CONNECTION_FAILED,			// ERROR WHEN CONNECTING
	SEND_FAILED,				// ERROR WHEN SENDING MESSAGE
	INVALID_USERNAME,			// INVALID USERNAME (e.g: too short/too long)
	SYSTEM_ERROR,				// ERROR OF THE SERVER
	CONNEXION_ERROR,			// CONNEXION ERROR WITH THE SERVER
	COMMAND_NOT_FOUND,			// COMMAND DO NOT EXIST
	MISSING_USERNAME,			// PLAYER FORGOT TO ENTER USERNAME
	NPC_NO_DIALOGUE,			// NO DIALOGUES AVAILABLE FOR THIS NPC
	PLAYER_NOT_FOUND,			// ERROR WHEN FINDING THE PLAYER
	ROOM_NOT_FOUND,				// ROOM NOT FOUND
	QUEST_NOT_FOUND,			// QUEST NOT FOUND
	MISSING_NPC,				// CLIENT FORGOT TO ADD ENTITY TO A COMMAND
	ITEM_NOT_WEAPON,			// ITEM IS NOT A WEAPON
	MISSING_ITEM,				// ITEM IS MISSING
	NOT_IN_COMBAT,				// CLIENT IS NOT IN A COMBAT
	NOT_YOUR_TURN,				// NOT THE CLIENT TURN
	ALREADY_IN_COMBAT,			// ENTITY IS ALREADY IS A COMBAT
	NO_MONEY,					// NOT ENOUGHT MONEY
	ENTITY_SPARED,				// ENTITY HAVE BEEN SPARED
	ENTITY_DEFEATED,			// ENTITY HAVE BEEN DEFEATED (BUT STAYS IN THE WORLD)
	EMPTY_CHAT_MESSAGE,			// MESSAGE OF PLAYER IS EMPTY
	NO_GROUP_INVITATION,
	ALREADY_INVITED,
	NOT_GROUP_LEADER,
	INVALID_CHAT_SCOPE,			// SCOPE OF CHAT COMMAND IS INVALID
	INVENTORY_FULL,				// INVENTORY FULL
	INVALID_ITEM				// INVALID_ITEM
};


std::string	getTCP_error(TCPErrorCode e);
std::string	getTCP_OK_operation(const std::string& msg);
