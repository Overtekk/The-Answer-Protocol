/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualItemWeapon.hpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 14:36:16 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:11:40 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include <string>

# include "raylib.h"
# include "gui/Items/VisualItem.hpp"


class VisualItemWeapon: public VisualItem
{
    private:
        Texture2D				    _obj_texture;
		const int					_OBJ_WIDTH = 13.0f;
		const int					_OBJ_HEIGHT = 18.0f;
        float                       _obj_scale;
    public:
        VisualItemWeapon(
            const std::string &id,
			const LoadedAssets &assets,
            float obj_scale = 2.0f);

        ~VisualItemWeapon() = default;

        // Draw item, if width and height are not specified, it will use original sprite width height
		void DrawWeaponIcon(float x, float y, float width = -1, float height = -1);
};

