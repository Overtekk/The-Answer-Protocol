/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ItemPickTextBox.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:58:16 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:09:46 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include <string>

# include "gui/HUD/TextBoxs/TextBoxInterface.hpp"


class ItemPickTextBox : public TextBoxInterface {
    protected:
        bool    *_picked_flag;
        int skip_key = KEY_ENTER;

    public:
        ItemPickTextBox(const std::string &msg, int font_size , bool *picked_flag);

        // Skip the box when the user pressed enter, it will set the picked_flag to true
        virtual void	skipTextBox() override;
};
