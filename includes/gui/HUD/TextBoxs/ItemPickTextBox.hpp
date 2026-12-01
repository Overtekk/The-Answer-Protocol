/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ItemPickTextBox.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:58:16 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/01 10:44:07 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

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
