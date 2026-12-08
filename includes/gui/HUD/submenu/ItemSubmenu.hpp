/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ItemSubmenu.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 10:49:05 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/08 10:04:49 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/Items/VisualItem.hpp"
# include "gui/Items/VisualItemKey.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "config/LoadedAssets.hpp"
# include <vector>
// # include "raylib.h"

# pragma once

class ItemSubmenu : public SubmenuInterface {
    private:
        // Text constants
        float		_text_scale = 40.0f;
        float       _spacing = 1.0f;
        float       _text_offset;
        float       _item_text_start_x;
        float       _item_text_start_y;


        std::vector<void (ItemSubmenu::*)()>	_updaters;
        std::vector<void (ItemSubmenu::*)()>	_drawers;
		int										_index;

        std::vector<VisualItem*>				_items;
        std::vector<VisualItemKey*>				_key_items;
		bool									tmp;

		// Increase or decrease the _SUBEMNU index according to user inputs
		void	_updateIndex();
    public:
        ItemSubmenu(
            VisualWorldState &data,
            ServerLink &link,
		    LoadedAssets &assets,
		    float scale = 1.0f
        );

/// SUB SUBMENU
		void	_updateUse();

		void	_updateToss();

		void	_updateKey();

		void	_drawUse();

		void	_drawToss();

		void	_drawKey();

// SUBMENU
		void	getInventory();

        void    updateSubmodul();

        void    drawSubmenu();

        ~ItemSubmenu() = default;
};
