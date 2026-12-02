/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RoomManager.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 13:44:56 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/02 15:03:20 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma  once

#include <cstddef>
# include <nlohmann/json.hpp>
# include <string>
# include <queue>
#include <unordered_map>

# include "config/Enums.hpp"
# include "gui/rooms/VisualRoom.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/entities/User.hpp"
# include "gui/GameCamera.hpp"
# include "raylib.h"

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

		// Search recursively if an element is in JSON object
		int										_isInJson(const json &data, std::string key);

		std::unordered_map<std::string, int>	_countItemByType(const json &data);

		VisualItem								*_createVisualItem(std::string &&name, std::string &&type) const;

    public:
        RoomManager(
            VisualWorldState &data,
           	ServerLink &link,
			User *user
        );

        ~RoomManager() = default;

		// return opposit coordinate for the new room based on the new room size
		Vector2		getOppositCoordinates(Direction direction);
		
		// Remove all items in the room that are not in the server response
		void									syncItems(const json &data);
		
		// add all VisualItemInRoom object (VisualItem in a room) returned by the look command to the current room
        void    	addItemsToRoom(const json &data);
		
		// get the look reply, call addItemsToRoom and set changing_room
		// variable to false when the current room is correctly updated
        bool    	updateRoomState();
        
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

        void		shutUp() { std::ignore = this->_user; std::ignore = this->_data; }
};
