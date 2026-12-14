/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   waiting_text_box.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:59:31 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:25:33 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>

# include "raylib.h"
# include "gui/HUD/TextBoxs/WaitingTextBox.hpp"
# include "gui/HUD/TextBoxs/TextBoxInterface.hpp"


WaitingTextBox::WaitingTextBox(
    const std::string &msg,
    int font_size
):  TextBoxInterface(msg, font_size)
{}

void	WaitingTextBox::skipTextBox() {
    if (IsKeyReleased(skip_key)) {
        skipped = true;
    }
}
