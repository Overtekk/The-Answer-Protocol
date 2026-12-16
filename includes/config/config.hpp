/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 10:04:27 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/16 13:56:42 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

// === SERVER ===
# define IP				"127.0.0.1"
# define SERVER_PORT	8080


// === GAME ===
# define MAX_PLAYERS			5
# define MAX_ITEMS_IN_INVENTORY	12


// === PATH OF THE WORLD DATA ===
# define DATA_PATH			"data/world_data.yaml"
# define DATA_SOUNDS_PATH	"data/sounds_data.yaml"
# define DATA_SPRITES_PATH	"data/sprites_data.yaml"


// === FLOOD ===
# define FLOOD_MAX_MESSAGES	20
# define FLOOD_WINDOW_MS	1000


// === LOGS ===
# define LOG_DIR			"logs"
