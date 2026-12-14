/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visual_worldstate.cpp                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 09:34:47 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:49:43 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <unordered_map>
# include <memory>
# include <iostream>
# include <tuple>
# include <string>

# include "gui/data/VisualWorldState.hpp"
# include "gui/rooms/VisualRoom.hpp"
# include "gui/entities/User.hpp"
# include "gui/Items/VisualItem.hpp"
# include "gui/Items/VisualItemWeapon.hpp"
# include "gui/Items/VisualItemKey.hpp"
# include "gui/Items/VisualItemConsumable.hpp"
# include "config/LoadedAssets.hpp"


VisualWorldState::VisualWorldState(
	const std::string &id,
	const Texture2D &texture,
	std::tuple<int, int> sprite_dim,
	float scale,
	const LoadedAssets &assets
):
    assets(assets),
    user(std::make_unique<User>(id, texture, sprite_dim, scale))
{
    for (auto room_tile_map: assets.tile_maps) {
        this->rooms.emplace(room_tile_map.first, std::make_unique<VisualRoom>(room_tile_map.second, room_tile_map.first));
    }
}

VisualItem*			VisualWorldState::getAddItem(const std::string &id) {
    try { return (this->items.at(id).get()); }
    catch(...)
    {
        this->items.emplace(id, std::make_unique<VisualItem>(id, this->assets));
		return (this->items.at(id).get());
    }
}

VisualItemWeapon*	VisualWorldState::getAddWeapon(const std::string &id)
{
	try { return ((VisualItemWeapon *)this->items.at(id).get()); }
    catch(...)
    {
        this->items.emplace(id, std::make_unique<VisualItemWeapon>(id, this->assets, 1.0f));
		return ((VisualItemWeapon *)this->items.at(id).get());
    }
}

VisualItemKey*		VisualWorldState::getAddKey(const std::string &id)
{
	try { return ((VisualItemKey *)this->items.at(id).get()); }
    catch(...)
    {
        this->items.emplace(id, std::make_unique<VisualItemKey>(id, this->assets));
		return ((VisualItemKey *)this->items.at(id).get());
    }
}

VisualItemConsumable*	VisualWorldState::getAddConsumable(const std::string &id)
{
	try { return ((VisualItemConsumable *)this->items.at(id).get()); }
    catch(...)
    {
        this->items.emplace(id, std::make_unique<VisualItemConsumable>(id, this->assets));
		return ((VisualItemConsumable *)this->items.at(id).get());
    }
}

VisualItem*             VisualWorldState::searchItem(const std::string &id) {
    for (auto &item : this->items) {
        if (item.first == id) {
            return (item.second.get());
        }
    }
    return (nullptr);
}


VisualRoom*	            VisualWorldState::getRoom(const std::string &id)
{
	try { return ((VisualRoom *)this->rooms.at(id).get()); }
    catch(...)
    {
        std::cout << "BIG ERROR =============================================\n";
		return (nullptr);
    }
}
