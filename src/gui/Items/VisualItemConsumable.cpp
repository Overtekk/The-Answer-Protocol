/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualItemConsumable.cpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 14:38:27 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/01 11:25:42 by nbuchy           ###   ########.fr       */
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
