/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DropItemTextBox.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 11:43:15 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/09 17:22:43 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "raylib.h"
# include "gui/HUD/TextBoxs/DropItemTextBox.hpp"
# include "gui/HUD/TextBoxs/TextBoxInterface.hpp"
# include <cmath>
# include <iostream>


DropItemTextBox::DropItemTextBox(const std::string &msg,
	int font_size,
	LoadedAssets &assets,
	int	*result
):
    TextBoxInterface(msg, font_size),
	_assets(assets),
	_result(result)
{}

void	DropItemTextBox::_updateChoice() {
    for (int key: _choice_keys) {
		if (IsKeyReleased(key)) {
			_choice = not _choice;
		}
	}
}

void	DropItemTextBox::skipTextBox() {
    _updateChoice();

	if (IsKeyReleased(_SELECT_KEY)) {
		if (_choice == true) {
			*_result = true;
		}
		else {
			*_result = false;
		}
		std::cout << "I will die\n";
		skipped = true;
	}
}

void	DropItemTextBox::displayText(float x, float y, Font font) {
	float	no_width = MeasureTextEx(font, "NO", FONT_SIZE, 5).x; // screen width of "no" text
	Vector2	yes_coordinate = Vector2{x + (_perimeter_box / 4.0f), y + 80}; // coor of the "yes" text
	Vector2	no_coordinate = Vector2{x + ((_perimeter_box / 4.0f) * 3) - no_width, y + 80};
	// position of the heart
	float	heart_x;
	float	heart_y;

	// Draw msg
    DrawTextEx(font, msg.c_str(), Vector2{x, y}, FONT_SIZE, 5, WHITE);

	// Draw selection (yes or not)
	DrawTextEx(font, "YES", yes_coordinate, FONT_SIZE, 5, WHITE);
	DrawTextEx(font, "NO", no_coordinate, FONT_SIZE, 5, WHITE);

	// set the heart coor according to the selection
	if (_choice == true) {
		heart_x = yes_coordinate.x - 25;
		heart_y = yes_coordinate.y + 13;
	}
	else {
		heart_x = no_coordinate.x - 25;
		heart_y = no_coordinate.y + 10;
	}

	DrawTexturePro(_assets.sprites.at("HUD"),
		_heart_src,
		Rectangle{heart_x, heart_y, _heart_src.width, _heart_src.height},
		{0, 0},
		0,
		WHITE);
}
