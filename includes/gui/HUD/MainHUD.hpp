/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MainHUD.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:36:29 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/04 11:58:00 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include "raylib.h"
# include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "gui/entities/User.hpp"
# include "config/LoadedAssets.hpp"
# include <memory>
# include <vector>

struct Submenu_struct {
	Rectangle							src_text;
	std::unique_ptr<SubmenuInterface>	submenu;
	Rectangle							_icon;
	Rectangle							_highlight_icon;
	Rectangle							_selected_icon;
};

class MainHUD {
    private:
        VisualWorldState    		&_data;
        ServerLink          		&_link;

        LoadedAssets        		&_assets;

        User                		*_user;

		Rectangle					_background{0, 0, float(GetScreenWidth()), 75};

		bool						_enable = false;
		int							_ENABLE_KEY = KEY_ESCAPE;

		// Icons constant
		float						_scale;
		Rectangle					_dest_text; // Text displayed when choosing the submenu (ITEM, EQUIP...)
		Rectangle					_dest_icon;
		float   					_icons_width; // width of all icons
		float   					_icons_offset; // offset betwen each icons
		float						_text_offset = 10; // offset betwen the start of the text and the edge of the window

		// Submenu
		std::vector<Submenu_struct>	_SUBMENU;
		int							_index = 0;
		bool						_selected = false;

		// Methods

		// Draw top menu with its icons and draw user money
		void	_drawSubmenuList();

		// Increase or decrease the _SUBEMNU index according to user inputs
		void	_updateIndex();
    public:

        MainHUD(
            VisualWorldState &data,
            ServerLink &link,
			LoadedAssets &assets,
			float scale = 2.0f
        );

		~MainHUD() = default;

		// Return if the menu system is enable
		bool	isEnable() const;

		// Update the menu, its state (enable or not)
		void	update();

		// Draw menu and submenu 
		void	drawMainHUD();

		void	shutUp() { std::ignore = _data; std::ignore = _link; std::ignore = _assets; std::ignore = _user; }
};
