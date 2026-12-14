/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RoomManager.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 13:44:56 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/14 14:46:47 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include <cstddef>
# include <string>
# include <queue>
# include <unordered_map>

# include <nlohmann/json.hpp>
# include "raylib.h"
# include "gui/rooms/VisualRoom.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/entities/User.hpp"
# include "gui/GameCamera.hpp"
# include "config/Enums.hpp"


using json = nlohmann::json;


class RoomManager
{
    private:
        VisualWorldState						&_data;
        ServerLink								&_link;

        User*									_user;
        VisualRoom*								_current_room;

		bool									_changing_room = false;
		Direction								_last_wrong_direction;

		std::queue<size_t>						_itemPickedPanding; // <-- used to know who is the first item picked up

		// Return a map that enumerate all the items (and their count) returned by the server (Ex: {"Sugar": 2, "Bandage": 1})
		std::unordered_map<std::string, int>	_countItemByType(const json &data);

		// Create (if the item doesn't already exist) and return a VisualItem of type "type" named "name"
		VisualItem								*_createVisualItem(const std::string &name, const std::string &type) const;

    public:
        RoomManager(
            VisualWorldState &data,
           	ServerLink &link,
			User *user
        );

        ~RoomManager() = default;

		// return opposit coordinate for the new room based on the new room size
		Vector2		getOppositCoordinates(Direction direction);

		// Remove all items in the room that are not in the server response and add missing items from the reply
		void		syncItems(const json &data);

		// Add a VisualItemInRoom to the current room
		void		addItemToCurrentRoom(VisualItem *item, const Vector2 &position);
		
		// get the look reply, call addItemsToRoom and set changing_room
		// variable to false when the current room is correctly updated
        bool    	updateRoomState();

		bool		setFirstRoom();

		// Change current room, set the player coordinates to the opposite
		// direction from the last room and set the changing_room
		// variable to false
		void		changeRoom(const std::string &room_id, Direction direction);

		// Update Items in room and their state
		void		updateItems();

		// Check if a player took an item and sand the TAKE command
        void    	checkItemsPickedUp();

		// Listen for TAKE reply and and calls the pickItem() function of the first picked item (from _itemPickedPanding)
		void		pickItems();

		// Update current room state
		void		updateRoom();
		// Draw current room
		void		drawRoom(GameCamera *camera);

		// Check if the player reached the limit of the current room and
		// init a room change if the server validate the move
		void		isPlayerOut();

		// Return a pointer to the current room
		VisualRoom	*getCurrentRoom();

		// Manually set the current room
		void		setCurrentRoom(const std::string &room_id);

        void		shutUp() { std::ignore = this->_user; std::ignore = this->_data; }
};
