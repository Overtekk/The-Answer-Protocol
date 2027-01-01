/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Enums.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/06 10:30:28 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/29 14:04:56 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

// MOVEMENT
enum class	Direction {NORTH, SOUTH, EAST, WEST, UNKNOWN};
// TYPE
enum class	ItemType {WEAPON, KEY, CONSUMABLE, UNKNOWN};
enum class	EnemyType {ENEMY, BOSS, NPC, SHOP, UNKNOWN};

// QUESTS
enum class	QuestStage {HAVE, COMPLETED, UNKNOWN};
enum class	QuestState {IN_PROGRESS, COMPLETED, NOT_FOUND};

// DIALOGUES
enum class	ValidDialogueKey {
	TALK_, SHOP_GREETING, NO_MONEY, BUY, REMOTE, QUIT,
	ENCOUNTER, CHECK_DEFAULT, NEUTRAL_, ACT_, CHECK_, LOW_HP, SPARE, KILLED, CAN_SPARE,
	UNKNOWN
};

// COMBAT
enum class CombatStatus {PLAYER_LOSE, ENTITY_LOSE, NOTHING};

// ERRORS (GasterManager)
enum class ReturnState {
	VALID,
	PLAYER_NOT_FOUND, ENTITY_NOT_FOUND, ROOM_NOT_FOUND, ITEM_NOT_FOUND, QUEST_NOT_FOUND, INVENTORY_FULL,
	ENTITY_NOT_IN_PLAYER_ROOM, ENTITY_NOT_ENEMY, ENTITY_ALREADY_IN_BATTLE, ENTITY_NOT_SHOP, ENTITY_SPARED, ENTITY_DEFEATED,
	ITEM_NOT_IN_PLAYER_ROOM, ITEM_NOT_IN_PLAYER_INVENTORY, ITEM_NOT_WEAPON,
	NO_MONEY
};

// ENEMIES
enum class EnemyBehavior {
	BASIC,
	VIROVIROKUN,
	MAUS,
	KAWKAW,
	SWATCHLINGS,
	GUARD_DOG,
	K_ROUND,
	QUEEN
};
