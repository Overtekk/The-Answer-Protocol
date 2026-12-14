/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualItemInRoom.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:02:45 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/01 14:40:03 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "raylib.h"
# include "gui/Items/VisualItemInRoom.hpp"
# include "gui/Items/VisualItem.hpp"
# include "gui/HUD/TextBoxs/TextBoxManager.hpp"
# include "gui/HUD/TextBoxs/ItemPickTextBox.hpp"
# include "gui/Animation.hpp"


VisualItemInRoom::VisualItemInRoom(
	VisualItem *item,
	float sprite_scale,
	Vector2 position
):
	_item(item),
	_position(position),
	_chest_sprits(Animation(_item->getChestSprite(),
                            {this->_CHEST_WIDTH, this->_CHEST_HEIGHT,},
                            2, 2, 0, 0.0f, false)),
	_sprite_scale(sprite_scale)
{
	this->_item_box = Rectangle {
        this->_position.x - this->_CHEST_WIDTH / 2.0f,
        this->_position.y - this->_CHEST_HEIGHT / 2.0f,
        float(_CHEST_WIDTH),
        float(_CHEST_HEIGHT)
    };
}

void    VisualItemInRoom::DrawInRoom()
    {
        this->_chest_sprits.drawCurentFrame(this->_position.x, this->_position.y, this->_sprite_scale);
    }
    
void    VisualItemInRoom::pickItem()
{
    this->_chest_sprits.setFrame(1);
    TextBoxManager::access().addTextBox<ItemPickTextBox>("You found a \"" + _item->getID() + " \"", &_picked);
    return ;
}

bool	VisualItemInRoom::isPicked() const {
    return (this->_picked);
}

void	VisualItemInRoom::resetItemState() {
    this->_chest_sprits.setFrame(0);
    this->_picked = false;
}

void VisualItemInRoom::setPos(const Vector2 &new_pos)
{
    this->_position = new_pos;
    this->_item_box.x = new_pos.x - this->_CHEST_WIDTH / 2.0f;
    this->_item_box.y = new_pos.y - this->_CHEST_HEIGHT / 2.0f;
}

const Vector2& VisualItemInRoom::getPos() const
{
    return (this->_position);
}

int VisualItemInRoom::getChestWidth() const
{
    return (this->_CHEST_WIDTH);
}

int VisualItemInRoom::getChestHeight() const
{
    return (this->_CHEST_HEIGHT);
}

const Rectangle 	&VisualItemInRoom::getItemBox() {
    return  (this->_item_box);
}

const std::string	&VisualItemInRoom::getItemID() const {
	return (this->_item->getID());
}
