/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RoomManager.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 13:45:19 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/02 15:39:55 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <cstddef>
# include <cstdlib>
# include <csetjmp>
# include <fcntl.h>
# include <iostream>
# include <raylib.h>
# include <string>
# include <nlohmann/json.hpp>
# include <vector>
# include <unordered_map>

# include "gui/GameCamera.hpp"
# include "gui/rooms/RoomManager.hpp"
# include "gui/Items/VisualItem.hpp"
# include "gui/Items/VisualItemInRoom.hpp"
# include "gui/rooms/VisualRoom.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/entities/User.hpp"
# include "config/Enums.hpp"
# include "utils.h"

using json = nlohmann::json;

RoomManager::RoomManager(
    VisualWorldState &data,
    ServerLink &link,
	User *user
):
    _data(data),
    _link(link),
    _user(user),
	_current_room(data.getRoom("spawn"))
{
	this->_last_wrong_direction = Direction::UNKNOWN;
}

Vector2			RoomManager::getOppositCoordinates(Direction direction) {
	Vector2 opposit_dir;

	if (direction == Direction::EAST) {
		opposit_dir.x = 10;
		opposit_dir.y = (this->_current_room->getHeight() - 10) / 2.0;
	}
	else if (direction == Direction::WEST) {
		opposit_dir.x = (this->_current_room->getWidth() - 10);;
		opposit_dir.y = (this->_current_room->getHeight() - 10) / 2.0;
	}
	else if (direction == Direction::NORTH) {
		opposit_dir.x = (this->_current_room->getWidth() - 10) / 2.0;;
		opposit_dir.y = (this->_current_room->getHeight() - 10);
	}
	else { // South
		opposit_dir.x = (this->_current_room->getWidth() - 10) / 2.0;;
		opposit_dir.y = 10;
	}
	return (opposit_dir);
}

int				RoomManager::_isInJson(const json &data, std::string obj) {
	int	count = 0;

	for (auto values : data) {
		if (values.is_structured() == true) {
			count += _isInJson(values, obj);
		}
		else if (values == obj) {
			count++;
		}
	}
	return (count);
}

std::unordered_map<std::string, int>	RoomManager::_countItemByType(const json &data) {
	std::unordered_map<std::string, int>	result;
	std::string								key;

	for (auto item_data : data.at("items")) {
		key = item_data[0];

		if (result.find(key) == result.end()) {
			result.emplace(key, 0);
		}
		result.at(key) += 1;
	}

	return (result);
}

VisualItem		*RoomManager::_createVisualItem(std::string &&name, std::string &&type) const{
		VisualItem	*item;

		if (type == "weapon") {
			std::cout << "(weapon item) ";
			item = this->_data.getAddWeapon(name);
		}
		else if (type == "key") {
			std::cout << "(key item) ";	
			item = this->_data.getAddKey(name);
		}
		else if (type == "consumable") {
			std::cout << "(consumable item) ";
			item = this->_data.getAddConsumable(name);
		}
		else {
			std::cout << "(untyped item) ";
			item = this->_data.getAddItem(name);
		}
	return (item);
}

void			RoomManager::syncItems(const json &data) {
	std::vector<size_t>						to_remove;
	std::unordered_map<std::string, int>	items_count = this->_countItemByType(data);
	int										count;
	VisualItem 								*unique_item;
	Vector2									creation_position;

	// Select all items in the room that are not in the server reply
	std::cout << "REMOVING [";
	for (auto &item : this->getCurrentRoom()->getItems()) {
		if (items_count.find(item.second.getItemID()) != items_count.end() and items_count.at(item.second.getItemID()) > 0) {
			items_count.at(item.second.getItemID()) -= 1;
		}
		else {
			to_remove.push_back(item.first);
			std::cout << item.second.getItemID() << ", ";
		}
	}
	std::cout << "]\n";
	
	for (size_t key : to_remove) {_current_room->removeItem(key); } // remove items that are no longer in the room

	// Add missing items from the server reply
	for (auto item_data : data.at("items")) {
		count = items_count.at(item_data[0]);

		if (count > 0) {
			unique_item = this->_createVisualItem(item_data[0], item_data[1]);
			std::cout << "ADDING [";
			for (int i = 0; i < count; i++) {
				std::cout << item_data[0] << ", ";
				creation_position = Vector2 {(float)(rand() % _current_room->getWidth()), (float)(rand() % (250 - 200 + 1) + 200)};
				this->_current_room->addItem(VisualItemInRoom(unique_item, 1.0f, creation_position));
				items_count.at(item_data[0]) -= 1;
			}
			std::cout << "]\n";
		}
	}
}

void    		RoomManager::addItemsToRoom(const json &data) {
	Vector2	creation_position;
	// this->_roomDifServer(data);
	this->_current_room->RemoveAllItems(); // remove all items

	for (auto item_data : data.at("items")) {
		VisualItem	*item;
		// Set a position for any new item created
		creation_position = Vector2 {(float)(rand() % 800), (float)(rand() % (250 - 200 + 1) + 200)};

		if (item_data[1] == "weapon") {
			std::cout << "weapon item ";
			item = this->_data.getAddWeapon(item_data[0]);
		}
		else if (item_data[1] == "key") {
			std::cout << "key item ";	
			item = this->_data.getAddKey(item_data[0]);
		}
		else if (item_data[1] == "consumable") {
			std::cout << "consumable item ";
			item = this->_data.getAddConsumable(item_data[0]);
		}
		else {
			std::cout << "untyped item ";
			item = this->_data.getAddItem(item_data[0]);
		}

		this->_current_room->addItem(VisualItemInRoom(item, 1.0f, creation_position));
	}

	std::cout << "TEST : sugar in room = [" << _isInJson(data.at("items"), "sugar") << "]\n";
}

bool    		RoomManager::updateRoomState() {
	std::string line = "";

	line = _link.getLookReply();
	if (line.empty()) {return(false) ;}
	
	std::cout << "Data recived, parsing started\n";
	this->syncItems(json::parse(line.substr(3)));
	//this->addItemsToRoom(json::parse(line.substr(3)));

	_changing_room = false;
	return (true);
}

void			RoomManager::changeRoom(const std::string &room_id, Direction direction) {
	this->_current_room = this->_data.getRoom(room_id);

	std::cout << "Current location = [" << room_id << "]\n";

	this->_user->setPos(this->getOppositCoordinates(direction));

	this->_link.send_commande("LOOK --details", Commande::LOOK);
}

void    		RoomManager::checkItemsPickedUp() {
	for (auto &item_pair : this->_current_room->getItems()) {
		VisualItemInRoom	item = item_pair.second;

		if (IsKeyReleased(KEY_E)) {
			if (CheckCollisionPointRec(this->_user->getPos(), item.getItemBox())) {
				_link.send_commande("TAKE " + item.getItemID(), Commande::TAKE);
				_itemPickedPanding.push(item_pair.first);
			}
		}
	}
}

void		RoomManager::pickItems() {
	std::string reply = _link.getTakeReply();
	if (reply == "" or reply.find("ERR 408") == 0) { return ; }
	
	_current_room->getItem(_itemPickedPanding.front())->pickItem();
	_itemPickedPanding.pop();
	std::cout << "queue size = [" << _itemPickedPanding.size() << "]\n";
}

void			RoomManager::updateItems() {
	this->checkItemsPickedUp();
	this->pickItems();
	this->getCurrentRoom()->updateItemInRoom();
}

void			RoomManager::updateRoom() {
	this->isPlayerOut();

	if (_changing_room == true) {
		this->updateRoomState();
	}

	this->updateItems();
}


void			RoomManager::isPlayerOut() {
	Direction direction = Direction::UNKNOWN;
	std::string response = "";
	Vector2		user_pos = this->_user->getPos();

	// reminder that tile map origine is at 0,0
	if (user_pos.x <= 0) {
		direction = Direction::WEST;
	}
	else if (user_pos.x >= (float)this->_current_room->getWidth()) {
		direction = Direction::EAST;
	}
	else if (user_pos.y <= 0) {
		direction = Direction::NORTH;
	}
	else if (user_pos.y >= (float)this->_current_room->getHeight()) {
		direction = Direction::SOUTH;
	}

	// if the player doesn't change room or tries to pass
	// twice through the same wrong direction
	if (direction == Direction::UNKNOWN or direction == this->_last_wrong_direction) {return ;}

	// get the respone
	response = this->_link.move(direction_to_string(direction));
	if (response.empty()) {
		return ;
	}
	if (response.find("ERR") == 0) {
		std:: cout << "DEBUG, NO PATH THIS WAY\n"; 
		_last_wrong_direction = direction;
		return;
	}

	_changing_room = true;
	size_t start_pos = response.find("=") + 1;
	size_t lenght = response.size() - start_pos;
	this->changeRoom(response.substr(start_pos, lenght), direction);
	_last_wrong_direction = Direction::UNKNOWN;
}

VisualRoom		*RoomManager::getCurrentRoom() {
	return (this->_current_room);
}

void			RoomManager::drawRoom(GameCamera *camera) {
	if (this->_changing_room == false){
		// Draw tile map
		DrawTMX(_current_room->getTileMap(), camera->getCamera(), NULL, 0, 0, WHITE);

		this->_current_room->drawItems();
	}
}
