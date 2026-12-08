/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   SubmenuInterface.hpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:27:45 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/08 11:13:26 by nbuchy           ###   ########.fr       */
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

		SubmenuInterface(
			VisualWorldState &data,
            ServerLink &link,
			LoadedAssets &assets,
			float scale = 1.0f
		);
    public:

		virtual			~SubmenuInterface() = default;

        virtual void    updateSubmodul() = 0;
    
        virtual void    drawSubmenu() = 0;
};
