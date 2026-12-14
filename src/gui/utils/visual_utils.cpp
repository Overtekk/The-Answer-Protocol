/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visual_utils.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 11:03:26 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/10 10:30:23 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <algorithm>

# include "raylib.h"
# include <nlohmann/json.hpp>


using json = nlohmann::json;


// check for collision between any type of object if they have at least coordinates
// and size
bool checkCollison(float x1, float y1, float w1, float h1, float x2, float y2, float w2, float h2)
{
	if ((x1 + w1 / 2 > x2 - w2 / 2 and x1 - w1 / 2 < x2 + w2 / 2)
	and (y1 + h1 / 2 > y2 - h2 / 2 and y1 - h1 / 2 < y2 + h2 / 2))
		return (true);
	return (false);
}

Vector2 clamp(const Vector2 &original, float max_x, float min_x, float max_y, float min_y) {
	(void)min_x;
	(void)min_y;

	return (
		Vector2{
			std::clamp(original.x, min_x, max_x),
			std::clamp(original.y, min_y, max_y)
		}
	);
}

int	countInJSON(const json &data, std::string obj) {
	int	count = 0;

	for (auto values : data) {
		if (values.is_structured() == true) {
			count += countInJSON(values, obj);
		}
		else if (values == obj) {
			count++;
		}
	}
	return (count);
}
