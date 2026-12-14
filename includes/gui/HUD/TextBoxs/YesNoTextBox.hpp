/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DropItemTextBox.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 11:45:40 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/11 11:50:05 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once


# include "config/LoadedAssets.hpp"
# include "raylib.h"
# include "gui/HUD/TextBoxs/TextBoxInterface.hpp"
# include <string>
# include <vector>


class YesNoTextBox : public TextBoxInterface {
    protected:
		LoadedAssets		&_assets;

		Rectangle			_heart_src = Rectangle{14, 399, 16, 16};
		float				_perimeter_box = 593.0 - 60; // 593.0 is the size of the background text box

		std::vector<int>	_choice_keys = {KEY_A, KEY_LEFT, KEY_D, KEY_RIGHT};
		int					_SELECT_KEY = KEY_ENTER;
		bool				_choice = true;

		int					*_result;

		void	_updateChoice();

    public:
        YesNoTextBox(const std::string &msg, int font_size, LoadedAssets &assets, int *result);

        // Skip the box when
        virtual void	skipTextBox() override;

		// Draw text;
		virtual void	displayText(float x, float y, Font font) override;

};
