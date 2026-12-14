/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gaster_shop.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:12:23 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/14 14:35:26 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <memory>
# include <string>
# include <unordered_map>

# include "base_class/entities/Player.hpp"
# include "base_class/entities/NPCShop.hpp"
# include "base_class/items/Item.hpp"
# include "core/QuestManager.hpp"
# include "server/manager/GasterManager.hpp"
# include "config/WorldConfig.hpp"
# include "config/WorldState.hpp"
# include "config/Enums.hpp"
# include "config/config_messages.h"
# include "utils/utils.h"
# include "config/config.hpp"


const std::string	GasterManager::enterShop(const std::string &player_name, const std::string& entity_id) {
	Player* player = getPlayer(player_name);
	if (!player)
		return "";

	player->setCurrentShop(entity_id);
	return _dialogue_manager.getGreetingsShopDialogue(entity_id);
}


const std::string	GasterManager::getShopItemsList(const std::string& player_name) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	std::string shop_id = player->getCurrentShop();
	const auto& it = _world_state.entities.find(shop_id);
	if (it == _world_state.entities.end()) {
		print_log_error("GasterManager", errCantFindEntity(shop_id));
		return "";
	}

	NPCShop* npc_shop = dynamic_cast<NPCShop*>(it->second.get());
	if (!npc_shop) {
		print_log_warn("GasterManager", errEntityNotShop(shop_id));
		return "";
	}

	return _shop_manager.formatNpcShopMap(npc_shop, _world_data.items);
}


ReturnState			GasterManager::buyItem(const std::string &player_name, const std::string& item_id) {
	Player* player = getPlayer(player_name);
	if (!player)
		return ReturnState::PLAYER_NOT_FOUND;

	std::string shop_id = player->getCurrentShop();
	const auto& it = _world_state.entities.find(shop_id);
	if (it == _world_state.entities.end()) {
		print_log_error("GasterManager", errCantFindEntity(shop_id));
		return ReturnState::ENTITY_NOT_FOUND;
	}

	NPCShop* npc_shop = dynamic_cast<NPCShop*>(it->second.get());
	if (!npc_shop) {
		print_log_warn("GasterManager", errEntityNotShop(shop_id));
		return ReturnState::ENTITY_NOT_SHOP;
	}

	if (!_shop_manager.doesHaveItem(npc_shop, item_id))
		return ReturnState::ITEM_NOT_FOUND;

	if (!_shop_manager.doesPlayerHaveMoney(npc_shop, player, item_id)) {
		print_log_warn("GasterManager", logPlayerNoMoney(player_name, item_id));
		return ReturnState::NO_MONEY;
	}
	if (player->getInventorySize() >= MAX_ITEMS_IN_INVENTORY) {
		print_log_warn("GasterManager", errInventoryFull(player_name));
		return ReturnState::INVENTORY_FULL;
	}


	Item* new_item = createItem(item_id);
	player->addItemToInventory(new_item);
	_shop_manager.buyObject(npc_shop, player, item_id);
	print_log("GasterManager", SuccessPlayerBought(player_name, item_id, shop_id));

	return ReturnState::VALID;
}


const std::string	GasterManager::leaveShop(const std::string &player_name) {
	Player* player = getPlayer(player_name);
	if (!player)
		return "";

	const std::string current_shop = player->getCurrentShop();
	player->setCurrentShop("");
	return _dialogue_manager.getLeaveShopDialogue(current_shop);

}


const std::string	GasterManager::getBuyOKmessage(const std::string &player_name) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	return _dialogue_manager.getBuyShopDialogue(player->getCurrentShop());
}


const std::string	GasterManager::getBuyNOmessage(const std::string &player_name) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	return _dialogue_manager.getNoMoneyShopDialogue(player->getCurrentShop());
}


const std::string	GasterManager::getPlayerMoney(const std::string &player_name) const {
	const Player* player = getPlayer(player_name);
	if (!player)
		return "";

	return std::to_string(player->getMoney()) + "$";
}
