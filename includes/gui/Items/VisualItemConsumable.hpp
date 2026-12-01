/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualItemConsumable.hpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 14:37:07 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/01 11:24:11 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include <string>
# include "gui/Items/VisualItem.hpp"

class VisualItemConsumable: public VisualItem
{
    public:
        VisualItemConsumable(
            const std::string &id,
			const LoadedAssets &assets);

        ~VisualItemConsumable() = default;
};