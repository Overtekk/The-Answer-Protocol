/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualItem.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 15:27:08 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/08 17:00:25 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "gui/Items/VisualItem.hpp"


VisualItem::VisualItem(
    const std::string &id,
	const LoadedAssets &assets
):
    _id(id),
    _chest_sprit(assets.sprites.at("chest"))
{}

const std::string	&VisualItem::getID() const {
    return (this->_id);
}

std::string	VisualItem::getCopyID() {
    return (this->_id);
}


const Texture2D		&VisualItem::getChestSprite() const{
    return (this->_chest_sprit);
}