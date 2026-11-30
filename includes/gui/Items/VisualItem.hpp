/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualItem.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 11:42:22 by nbuchy            #+#    #+#             */
/*   Updated: 2026/11/30 15:33:51 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include <string>

# include "raylib.h"
# include "gui/Animation.hpp"
# include "config/LoadedAssets.hpp"

class VisualItem
{
    protected:
		std::string					_id;
        Vector2						_position = {0.0f, 0.0f};
		const int					_CHEST_WIDTH = 20.0f;
		const int					_CHEST_HEIGHT = 20.0f;
        Animation					_chest_sprits; // chest is for the item placed on the room
	
		Rectangle 					_item_box; // used for collision
		float						_sprite_scale;
	public:
		bool						_picked = false;

        VisualItem(
			const std::string &id,
			const LoadedAssets &assets,
			float sprite_scale);

        ~VisualItem() = default;

		// Draw item representation when it's in a room (it's a chest)
		void 				DrawInRoom();

		void 				pickItem();

		bool				isPicked() const;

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

		// Return item id
		const std::string	&getID() const;
};
