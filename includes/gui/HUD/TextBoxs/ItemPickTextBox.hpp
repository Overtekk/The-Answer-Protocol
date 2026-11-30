/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ItemPickTextBox.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:58:16 by nbuchy            #+#    #+#             */
/*   Updated: 2026/11/30 14:24:17 by nbuchy           ###   ########.fr       */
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

        // Skip the box when the timer ended (default = 2.0s)
        virtual void	skipTextBox() override;
};
