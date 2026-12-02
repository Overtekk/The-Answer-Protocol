/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualRoom.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 12:00:27 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/02 16:18:16 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cstddef>
# include <unordered_map>
# include <string>
# include <tuple>
# include <iostream>

# include "raytmx.h"

# include "gui/rooms/VisualRoom.hpp"
# include "gui/Items/VisualItemInRoom.hpp"
#include "utils.h"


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

    auto result = this->items.emplace(_keys, std::move(item)); // we use move to avoid copying the item when emplace create the pair
    std::cout << "KEY = [" << _keys << "] " << "CREATION = [" << result.second << "]";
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
            it->second.resetItemState();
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

TmxMap                                          *VisualRoom::getTileMap() {
    return (this->tile_map);
}

void	VisualRoom::drawItems() {
    for (auto &item : this->items) {
        item.second.DrawInRoom();
    }
}

void    VisualRoom::drawRoom() {
    pass;
}
