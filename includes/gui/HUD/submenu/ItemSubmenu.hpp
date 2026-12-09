/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ItemSubmenu.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 10:49:05 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/09 17:14:14 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/Items/VisualItem.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "config/LoadedAssets.hpp"
# include "raylib.h"
#include <cstddef>
# include <string>
# include <unordered_map>
# include <vector>
// # include "raylib.h"

# pragma once

class ItemSubmenu : public SubmenuInterface {
    private:
        // box constant
        float                                       _top_bg_x; // top x coordinate of the box background
        float                                       _top_bg_y; // top y coodinate of the box background

        // Text constants
        std::vector<std::string>                    _actions = {"USE", "TOSS", "KEY"}; // list of "sub-submenu possible"
        std::unordered_map<std::string, Vector2>    _actions_size; // size of the text of each sub-submenu
        float		                                _text_scale = 40.0f; // size of the text
        float                                       _spacing = 1.0f; // spacing betwen each letter
        float                                       _text_offset; // space betwen each actions

        // Item draw constants
        Rectangle                                   _items_draw_box; // box perimeter where item id are displayed

        std::vector<void (ItemSubmenu::*)()>	    _updaters;
        std::vector<void (ItemSubmenu::*)()>	    _drawers;
		int										    _index = 0;
		bool										_selected = false;

        std::vector<VisualItem*>				    _items;
        std::vector<VisualItem*>				    _key_items;
		size_t										_items_index = 0;
		size_t										_key_items_index = 0;
		bool									    tmp = false;

		std::string									_item_to_drop = "";
		int											_dropped = -1;

		// Increase or decrease the _SUBEMNU index according to user inputs
		void	_updateIndex();

		// Display items id in the box perimeter
        void    _displayItemID(std::vector<VisualItem *> &items, size_t index);

		int		_updateItemIndex(size_t index, size_t vector_size);

		void	_sendDrop();

		// recive server drop reply and order to update inventory
		void	_reciveDrop();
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

        int    	updateSubmodul();

        void    drawSubmenu();

        ~ItemSubmenu() = default;
};
