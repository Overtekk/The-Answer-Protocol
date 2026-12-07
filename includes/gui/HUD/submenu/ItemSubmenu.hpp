/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ItemSubmenu.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 10:49:05 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/07 09:56:04 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "config/LoadedAssets.hpp"
# include "raylib.h"

# pragma once

class ItemSubmenu : public SubmenuInterface {
    private:
        // Text constants
        float		_text_scale = 2.0;
        float       _spacing = 10.0;
        Vector2   	_use_size;
        Vector2   	_toss_size;
        Vector2   	_key_size;
        float       _text_offset;
		// float		_text_offset = 10; // offset betwen the start of the text and the edge of the box
        
    public:
        ItemSubmenu(
            VisualWorldState &data,
            ServerLink &link,
		    LoadedAssets &assets,
		    float scale = 1.0f
        );

        void    updateSubmodul();

        void    drawSubmenu();

        ~ItemSubmenu() = default;
};
