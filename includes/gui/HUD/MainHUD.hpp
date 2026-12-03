/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MainHUD.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:36:29 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/03 16:16:37 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include "raylib.h"
// # include "gui/HUD/submenu/SubmenuInterface.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "gui/entities/User.hpp"
# include "config/LoadedAssets.hpp"
# include <vector>

struct Submenu_struct {
	Rectangle			src_text;
	// SubmenuInterface	*submenu;
	Rectangle			_icon;
	Rectangle			_highlight_icon;
	Rectangle			_selected_icon;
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
		Rectangle					_dest_text;
		Rectangle					_dest_icon;
		float   					_icons_width;
		float   					_icons_offset;
		float						_text_offset = 10;

		// Submenu
		std::vector<Submenu_struct>	_SUBMENU;
		int							_index = 0;

		// Methods

		void	_drawSubmenuList();

		void	_updateIndex();
    public:

        MainHUD(
            VisualWorldState &data,
            ServerLink &link,
			LoadedAssets &assets,
			float scale = 2.0f
        );

		~MainHUD() = default;

		bool	isEnable() const;

		void	update();

		void	drawMainHUD();

		void	shutUp() { std::ignore = _data; std::ignore = _link; std::ignore = _assets; std::ignore = _user; }
};
