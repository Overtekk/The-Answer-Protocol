/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualRoom.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 10:45:11 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/11 14:02:02 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

#include <cstddef>
# include <unordered_map>
# include <string>
# include <tuple>

# include "raytmx.h"
# include "gui/Items/VisualItemInRoom.hpp"

class VisualRoom
{
    private:
        std::unordered_map<size_t, VisualItemInRoom>   items;

		TmxMap										        *tile_map;
        std::tuple<int, int>                                size;

        size_t                                              _keys = 0;
    public:
        const std::string                                   name;

        VisualRoom(
			TmxMap *tile_map,
            const std::string name
		);

        ~VisualRoom() = default;

        // Add a VisualItemInRoom obj to the room, automatically generate a key local to the room
        void    										    addItem(VisualItemInRoom &&item);

        // Get an item by it's key
        VisualItemInRoom									*getItem(size_t key);

        // Remove a specifique item by it's key
        bool                                                removeItem(size_t key);

        // Remove all item picked up from the room, when removed their state is reset
        void                                                updateItemInRoom();

        // Return the map of all items in the room (should be used only for iteration and calling object's methods)
		// avoid remove or add item with this method
		std::unordered_map<size_t, VisualItemInRoom>   		&getItems();

        // Clean the items dict of the room
        void                                                RemoveAllItems();

        // Return room width
        int                                                 getWidth();
        // Return room height
        int                                                 getHeight();
        
        // Draw the room and its items
		void											    drawItems();

		// Check if the rectangle collide with on of the Tile map Object, return true if collision else false
		bool		                                        checkMapCollision(const Rectangle &user_foot);

		// Return the room tile map
		TmxMap                                              *getTileMap();
};
