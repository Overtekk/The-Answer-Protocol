/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visual_room.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 12:00:27 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:29:59 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <cstddef>
# include <unordered_map>
# include <string>
# include <tuple>

# include "raytmx.h"

# include "gui/rooms/VisualRoom.hpp"
# include "gui/Items/VisualItemInRoom.hpp"
# include "utils/utils.h"


VisualRoom::VisualRoom(
    TmxMap *tile_map,
    const std::string name
):
    tile_map(tile_map),
	size(std::make_tuple(tile_map->width * tile_map->tileWidth, tile_map->height * tile_map->tileHeight)),
	name(name)
{}

void                                            VisualRoom::addItem(VisualItemInRoom &&item) {
    // Search for a key not already used in case we reached size_t max
    while (this->items.find(_keys) != this->items.end()) {
        _keys++;
    }

    this->items.emplace(_keys, std::move(item)); // we use move to avoid copying the item when emplace create the pair
    _keys++;
}

VisualItemInRoom                                *VisualRoom::getItem(size_t key) {
    if (this->items.find(key) == this->items.end()) {return (nullptr);}
    return (&(this->items.at(key)));
}

bool                                            VisualRoom::removeItem(size_t key) {
    return (this->items.erase(key));
}

void                                            VisualRoom::updateItemInRoom() {
    for (auto it = items.begin(); it != items.end(); ) {
        if (it->second.isPicked() == true) {
            it = items.erase(it); // --> il renvoit l'iterateur suivant, pratique pour eviter les effets de bord
        }
        else {
            it++;
        }
    }
}

std::unordered_map<size_t, VisualItemInRoom>   &VisualRoom::getItems() {
    return (this->items);
}

void                                            VisualRoom::RemoveAllItems() {
    this->items.clear();
}

int												VisualRoom::getWidth() {
	return (std::get<0>(this->size));
}

int												VisualRoom::getHeight() {
	return (std::get<1>(this->size));
}

bool			                                VisualRoom::checkMapCollision(const Rectangle &user_foot) {
    if (tile_map->layersLength <= 1) { return false;} // used for a map with a bad structur

    TmxLayer 	*object_layers = tile_map->layers[3].layers; // we collect all the sub layer from the 3rd level
	int32_t		nb_layers = tile_map->layers[3].layersLength; // how many sub layer we have
	int 		i = 0;

	while (i < nb_layers) {
        // exact allows you to select the layer type, here it's objectGroup used by Tiled for collisons
        if (CheckCollisionTMXObjectGroupRec((object_layers + i)->exact.objectGroup, user_foot, nullptr) == 1) {
            return (true);
        }
		i++;
	}
    return (false);
}

TmxMap                                          *VisualRoom::getTileMap() {
    return (this->tile_map);
}

void	VisualRoom::drawItems() {
    for (auto &item : this->items) {
        item.second.DrawInRoom();
    }
}
