/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualItem.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 11:42:22 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/08 17:00:34 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include <string>

# include "config/LoadedAssets.hpp"
#include "raylib.h"

class VisualItem
{
    protected:
		std::string					_id;
		Texture2D					_chest_sprit;
	public:

        VisualItem(
			const std::string &id,
			const LoadedAssets &assets);

        virtual ~VisualItem() = default;

		// Return item id
		const std::string	&getID() const;

		// Return a copy of the id
		std::string			getCopyID();

		const Texture2D		&getChestSprite() const;
};
