/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visual_item_consumable.cpp                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 14:38:27 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:25:42 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>

# include "gui/Items/VisualItem.hpp"
# include "gui/Items/VisualItemConsumable.hpp"


VisualItemConsumable::VisualItemConsumable(
    const std::string &id,
	const LoadedAssets &assets
):
    VisualItem(id, assets) {}
