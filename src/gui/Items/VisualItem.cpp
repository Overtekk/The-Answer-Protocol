/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualItem.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 15:27:08 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/01 09:36:06 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "raylib.h"
# include "gui/HUD/TextBoxs/TextBoxManager.hpp"
# include "gui/HUD/TextBoxs/ItemPickTextBox.hpp"
# include "gui/Items/VisualItem.hpp"
# include "gui/Animation.hpp"


VisualItem::VisualItem(
    const std::string &id,
	const LoadedAssets &assets,
	float sprite_scale
):
    _id(id),
    _chest_sprits(Animation(assets.sprites.at("chest"),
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

    void VisualItem::DrawInRoom()
    {
        this->_chest_sprits.drawCurentFrame(this->_position.x, this->_position.y, this->_sprite_scale);
    }
    
void    VisualItem::pickItem()
{
    this->_chest_sprits.setFrame(1);
    TextBoxManager::access().addTextBox<ItemPickTextBox>("You found a \"" + _id + " \"", &_picked);
    return ;
}

bool	VisualItem::isPicked() const {
    return (this->_picked);
}

void	VisualItem::resetItemState() {
    this->_chest_sprits.setFrame(0);
    this->_picked = false;
}

void VisualItem::setPos(const Vector2 &new_pos)
{
    this->_position = new_pos;
    this->_item_box.x = new_pos.x - this->_CHEST_WIDTH / 2.0f;
    this->_item_box.y = new_pos.y - this->_CHEST_HEIGHT / 2.0f;
}

const Vector2& VisualItem::getPos() const
{
    return (this->_position);
}

int VisualItem::getChestWidth() const
{
    return (this->_CHEST_WIDTH);
}

int VisualItem::getChestHeight() const
{
    return (this->_CHEST_HEIGHT);
}

const Rectangle 	&VisualItem::getItemBox() {
    return  (this->_item_box);
}

const std::string	&VisualItem::getID() const {
    return (this->_id);
}
