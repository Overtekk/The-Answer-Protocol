/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualItemConsumable.hpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 14:37:07 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:11:16 by roandrie         ###   ########.fr       */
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
