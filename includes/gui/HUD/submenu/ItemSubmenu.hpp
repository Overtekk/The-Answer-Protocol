/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ItemSubmenu.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 10:49:05 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/08 16:14:16 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/Items/VisualItem.hpp"
# include "gui/Items/VisualItemKey.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "config/LoadedAssets.hpp"
#include "raylib.h"
#include <string>
# include <unordered_map>
# include <vector>
// # include "raylib.h"

# pragma once

class ItemSubmenu : public SubmenuInterface {
    private:
        // Text constants
        std::vector<std::string>                    _actions = {"USE", "TOSS", "KEY"}; // list of "sub-submenu possible"
        std::unordered_map<std::string, Vector2>    _actions_size; // size of the text of each sub-submenu
        float		                                _text_scale = 40.0f; // size of the text
        float                                       _spacing = 1.0f; // spacing betwen each letter
        float                                       _text_offset; // space betwen each actions
        
        // Item draw constants
        Rectangle                                   _items_draw_box;
        // Vector2                                     _item_text_start_pos; // position of the first item to display


        std::vector<void (ItemSubmenu::*)()>	    _updaters;
        std::vector<void (ItemSubmenu::*)()>	    _drawers;
		int										    _index = 0;

        std::vector<VisualItem*>				    _items;
        std::vector<VisualItemKey*>				    _key_items;
		bool									    tmp = false;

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
