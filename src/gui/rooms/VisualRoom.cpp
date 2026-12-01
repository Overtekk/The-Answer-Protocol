/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualRoom.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 12:00:27 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/01 09:33:47 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <unordered_map>
# include <string>
# include <tuple>
# include <iostream>

# include "raytmx.h"

# include "gui/rooms/VisualRoom.hpp"
# include "gui/Items/VisualItem.hpp"
#include "utils.h"


VisualRoom::VisualRoom(
    TmxMap *tile_map,
    const std::string name
):
    tile_map(tile_map),
	size(std::make_tuple(tile_map->width * tile_map->tileWidth, tile_map->height * tile_map->tileHeight)),
	name(name)
{}

void    VisualRoom::addItem(VisualItem *item, const std::string &id) {
    auto result = this->items.emplace(id, item);
    if (result.second == false) {
        std::cout << "not added\n";
    }
    else {
        std::cout << "added\n";
    }
}

bool                                            VisualRoom::removeItem(const std::string &id) {
    return (this->items.erase(id));
}

void                                            VisualRoom::updateItemInRoom() {
    for (auto it = items.begin(); it != items.end(); ) {
        if (it->second->isPicked() == true) {
            it->second->resetItemState();
            it = items.erase(it); // --> il renvoit l'iterateur suivant, pratique pour eviter les effets de bord
        }
        else {
            it++;
        }
    }
}

std::unordered_map<std::string, VisualItem*>	&VisualRoom::getItems() {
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
    for (auto item : this->items) {
        item.second->DrawInRoom();
    }
}

void    VisualRoom::drawRoom() {
    pass;
}
