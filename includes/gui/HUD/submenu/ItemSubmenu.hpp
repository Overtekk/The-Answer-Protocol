/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ItemSubmenu.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 10:49:05 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/14 16:22:46 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/Items/VisualItem.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "config/LoadedAssets.hpp"
# include "raylib.h"
# include <cstddef>
# include <string>
# include <unordered_map>
# include <vector>

# pragma once

class ItemSubmenu : public SubmenuInterface {
    private:
		RoomManager									*_rooms = _user->getRoomManager();

        // Box constant
        float                                       _top_bg_x; // top x coordinate of the box background
        float                                       _top_bg_y; // top y coodinate of the box background

        // Text constants
		float										_offset_heart_text = 25.0f; // offset betwen 
        std::vector<std::string>                    _actions = {"USE", "TOSS", "KEY"}; // list of "sub-submenu possible"
        std::unordered_map<std::string, Vector2>    _actions_size; // size of the text of each sub-submenu
        float                                       _action_y;
        float                                       _spacing = 1.0f; // spacing betwen each letter
        float                                       _text_offset; // space betwen each actions
		int											_max_char_lenght = 15;
		float										_avg_max_id_size;
        float                                       _items_id_x_space; // horizontal space betwen each item id
        size_t                                      _item_per_row = 6;

        // Item draw constants
        Rectangle                                   _items_draw_box; // box perimeter where item id are displayed

        // Sub-submenu variables
        std::vector<void (ItemSubmenu::*)()>	    _updaters;
        std::vector<void (ItemSubmenu::*)()>	    _drawers;
		int										    _index = 0;
		bool										_selected = false;

        // inventory variables
        std::vector<VisualItem*>				    _usable_items;
        std::vector<VisualItem*>				    _toss_items;
        std::vector<VisualItem*>				    _key_items;
		size_t										_usable_items_index = 0;
		size_t										_toss_items_index = 0;
		size_t										_key_items_index = 0;
		bool									    _inventory_updated = false;

        // drop variables
		std::string									_item_to_drop = "";
		int											_dropped = -1; // return value of the YesNoTextBox, -1 = no answer, 0 = no, 1 = yes. used to drop an item

        // use variable
        std::string                                 _item_to_use = "";
        int                                         _used = -1; // return value of the YesNoTextBox, -1 = no answer, 0 = no, 1 = yes. used to drop an item

		void	_resetItemsIndex();

		// Increase or decrease the _SUBEMNU index according to user inputs
		void	_updateIndex();

		// Display items id in the box perimeter
        void    _displayItemID(std::vector<VisualItem *> &items, size_t index);

        // update index of the given vector, return the new index
		int		_updateItemIndex(size_t index, size_t vector_size);

        // Send drop commande to the server with the item id in "_item_to_drop"
		void	_sendDrop();

		// recive server drop reply and order to update inventory
		void	_reciveDrop();

		void	_sendUse();

		// recive server drop reply and order to update inventory
		void	_reciveUse();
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
