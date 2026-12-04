/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   SubmenuInterface.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 10:42:31 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/04 10:46:39 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "gui/connection/ServerLink.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "config/LoadedAssets.hpp"
# include "gui/HUD/submenu/SubmenuInterface.hpp"

SubmenuInterface::SubmenuInterface(
    VisualWorldState &data,
    ServerLink &link,
	LoadedAssets &assets,
	float scale
):
    _data(data),
    _link(link),
    _assets(assets),
    _user(data.user.get()),
    _scale(scale)
{}
