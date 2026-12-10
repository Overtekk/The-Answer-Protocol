/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   objects_loader.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 16:25:21 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:21:22 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <tuple>
# include <iostream>
# include <memory>

# include "gui/data/VisualWorldState.hpp"
# include "config/WorldConfig.hpp"


// void    create_items(WorldConfig& config, VisualWorldState& data, const LoadedAssets &assets)
// {
//     std::unique_ptr<VisualItem> item;

//     for (auto items_config : config.items) {
//         switch (items_config.second.type) {
//             case ItemType::WEAPON :
//                 item = std::make_unique<VisualItemWeapon>(items_config.first, assets, 2.0f);
//                 break;
//             case ItemType::KEY :
//                 item = std::make_unique<VisualItemKey>(items_config.first, assets, 2.0f);
//                 break;
//             case ItemType::CONSUMABLE :
//                 item = std::make_unique<VisualItemConsumable>(items_config.first, assets, 2.0f);
//                 break;
//             default:
//                 item = std::make_unique<VisualItem>(items_config.first, assets, 2.0f);
//         }
//         auto [it, boolean] = data.items.emplace(
//                 items_config.first,
//                 std::move(item)
//         );
//         item.reset();


//         if (boolean == false)
//         {
//             print_warning("Can't add item " + items_config.first + " skipping");
//         }
//     }
// }

bool    LoadData(WorldConfig& config, VisualWorldState& data, const LoadedAssets &assets)
{
    data.user = std::make_unique<User>("Kris", assets.sprites.at("player"), std::make_tuple(19, 38), 2.0f);

    std::ignore = config;

    std::cout << "Printing data\n";
    return (true);
}
