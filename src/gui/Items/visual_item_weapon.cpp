/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visual_item_weapon.cpp                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 14:38:04 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:26:14 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>

# include "raylib.h"
# include "gui/Items/VisualItemWeapon.hpp"


VisualItemWeapon::VisualItemWeapon(
    const std::string &id,
	const LoadedAssets &assets,
    float obj_scale
):
	VisualItem(id, assets),
	_obj_texture(assets.sprites.at("ItemsIcons")),
    _obj_scale(obj_scale)
{}

void VisualItemWeapon::DrawWeaponIcon(float x, float y, float width, float height){
    if (width < 0)
        width = this->_OBJ_WIDTH;
    if (height < 0)
        height = this->_OBJ_HEIGHT;

    Rectangle src = Rectangle{
        .x = 0,
        .y = 0,
        .width = (float)this->_OBJ_WIDTH,
        .height = (float)this->_OBJ_HEIGHT
    };

    Rectangle dest = Rectangle{
        .x = x,
        .y = y,
        .width = width * this->_obj_scale,
        .height = height * this->_obj_scale,
    };

    DrawTexturePro(this->_obj_texture, src, dest, {width / 2, height / 2}, 0, WHITE);
}
