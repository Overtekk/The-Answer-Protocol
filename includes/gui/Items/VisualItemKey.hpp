/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VisualItemKey.hpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 14:36:35 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:11:34 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include <string>

# include "gui/Items/VisualItem.hpp"


class VisualItemKey: public VisualItem
{
    public:
        VisualItemKey(
            const std::string &id,
			const LoadedAssets &assets);

        ~VisualItemKey() = default;
};
