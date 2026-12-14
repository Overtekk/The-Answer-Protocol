/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visual_item_key.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 14:38:44 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:26:03 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>

# include "gui/Items/VisualItem.hpp"
# include "gui/Items/VisualItemKey.hpp"


VisualItemKey::VisualItemKey(
    const std::string &id,
	const LoadedAssets &assets
):
    VisualItem(id, assets) {}
