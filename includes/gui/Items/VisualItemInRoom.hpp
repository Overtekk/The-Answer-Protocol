/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualItemInRoom.hpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:02:51 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:11:26 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include <string>

# include "raylib.h"
# include "gui/Animation.hpp"
# include "gui/Items/VisualItem.hpp"


class VisualItemInRoom {
	private:
		VisualItem	*_item;

        Vector2		_position = {0.0f, 0.0f};
		const int	_CHEST_WIDTH = 20.0f;
		const int	_CHEST_HEIGHT = 20.0f;
        Animation	_chest_sprits; // chest is for the item placed on the room

		Rectangle 	_item_box; // used for collision
		float		_sprite_scale;
		bool		_picked = false;
	public:

	VisualItemInRoom(
		VisualItem *item,
		float sprite_scale,
		Vector2 position = {0.0f, 0.0f}
	);

	~VisualItemInRoom() = default;

	// Draw item representation when it's in a room (it's a chest)
	void 				DrawInRoom();

	// Set the cheast sprite to open and creat a text Box
	void 				pickItem();

	// Return the picked flage
	bool				isPicked() const;

	// Set the picked flag to false and reset the cheast sprite
	void				resetItemState();

	// Set object coordinates
	void				setPos(const Vector2 &new_pos);

	// Return object coordinates
	const Vector2& 		getPos() const;

	// Return chest sprite Width
	int 				getChestWidth() const;

	// Return chest sprite Height
	int 				getChestHeight() const;

	// Return chest box collision
	const Rectangle 	&getItemBox();

	// Return unique VisualItem ID (name)
	const std::string	&getItemID() const;
};
