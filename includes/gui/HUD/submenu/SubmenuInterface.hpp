/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   SubmenuInterface.hpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:27:45 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 15:33:26 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include "raylib.h"
# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "gui/entities/User.hpp"
# include "config/LoadedAssets.hpp"


class SubmenuInterface {
    protected:
	 	VisualWorldState    		&_data;
        ServerLink          		&_link;

        LoadedAssets        		&_assets;

        User                		*_user;

		int							_select_key = KEY_ENTER;

		Rectangle					_background_src; // must be initialised in childrens
		Rectangle					_background_dest; // must be initialised in childrens
		Rectangle					_heart_src = Rectangle{14, 399, 16, 16};

		float						_scale;
		float		                _text_scale = 40.0f;
        float                       _font_height = (_text_scale * 15) / 40;
        float                       _font_shift = (_text_scale * 11) / 40;
		float                       _vertical_list_offset = 15; // vertical space between each text displayed on a list

		SubmenuInterface(
			VisualWorldState &data,
            ServerLink &link,
			LoadedAssets &assets,
			float scale = 1.0f
		);
    public:

		virtual			~SubmenuInterface() = default;

        virtual int    	updateSubmodul() = 0;
    
        virtual void    drawSubmenu() = 0;
};
