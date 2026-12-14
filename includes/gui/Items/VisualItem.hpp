/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualItem.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 11:42:22 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:11:09 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include <string>

# include "raylib.h"
# include "config/LoadedAssets.hpp"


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
