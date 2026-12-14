/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   item_pick_text_box.cpp                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:35 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:25:05 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>

# include "gui/HUD/TextBoxs/ItemPickTextBox.hpp"
# include "gui/HUD/TextBoxs/TextBoxInterface.hpp"


ItemPickTextBox::ItemPickTextBox(
    const std::string &msg,
    int font_size ,
    bool *picked_flag
):
    TextBoxInterface(msg, font_size),
    _picked_flag(picked_flag)
{}

void		ItemPickTextBox::skipTextBox() {
    if (IsKeyReleased(skip_key)) {
        *_picked_flag = true;
        skipped = true;
    }
}
