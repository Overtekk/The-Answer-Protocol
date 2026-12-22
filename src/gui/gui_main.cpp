/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gui_main.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nomin <nomin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 12:13:57 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/22 14:12:39 by nomin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <tuple>
# define HOXML_IMPLEMENTATION
# define RAYTMX_IMPLEMENTATION

# include <string>
# include <poll.h>
# include <csignal>
# include <iostream>

# include "raylib.h"
# include "gui/HUD/TextBoxs/TextBoxManager.hpp"
# include "gui/HUD/MainHUD.hpp"
# include "gui/connection/ServerLink.hpp"
# include "server/TCPEnumsType.hpp"
# include "gui/rooms/RoomManager.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "gui/GameCamera.hpp"
# include "gui/entities/User.hpp"
# include "config/LoadedAssets.hpp"
# include "config/config.hpp"
# include "config/config_messages.h"
# include "utils/parser.h"
# include "utils/gui.h"
# include "gui/entities/VisualPlayer.hpp"


void	debugEvent(ServerLink &connection, EventType type);

static int gui_parser(WorldConfig& world_data) {
	YAML::Node root = load_file(DATA_PATH);
	YAML::Node root_sounds = load_file(DATA_SOUNDS_PATH);
	YAML::Node root_sprites = load_file(DATA_SPRITES_PATH);
	if (root.IsNull() or root_sounds.IsNull() or root_sprites.IsNull())
		return EXIT_FAILURE;

	std::queue<YAML::Node> nodes_list;
	nodes_list.push(root);
	nodes_list.push(root_sounds);
	nodes_list.push(root_sprites);

	if (!parse_file_for_gui(nodes_list, world_data)) {
		std::cerr << INVALID_DATA;
		return 1;
	 }

	 return 0;
}


static void graphic(WorldConfig& world_config, int argc, char** argv)
{
	InitWindow(800, 450, "raylib example - basic window");
    SetTargetFPS(60);
	SetExitKey(KEY_DELETE);

	ServerLink			connection(argc, argv);

	LoadedAssets		assets;
	LoadAssets(world_config, assets);
	VisualWorldState	data("Kris", assets.sprites.at("player"), std::make_tuple(19, 38), 1.0f, assets);
	RoomManager			room(data, connection, data.user.get());
	// initiat the texture for the singleton TextBoxManager Class
	TextBoxManager::access().loadAssets(assets);
	VisualPlayer		chris("Chris", assets.sprites.at("player2"), std::make_tuple(19, 38), 1.0f);
	
	connection.send_commande("CONNECT Nomi", Commande::CONNECT);
	
	data.user->giveRoomManager(&room);
	data.user->setPos(Vector2 {400, 225});
	chris.setPos(Vector2 {400, 225});
	
	MainHUD				hud(data, connection, assets);
	GameCamera			camera(data.user.get(), data.user->getPos(), 2.0);

	// Connect the player
	while (connection.connect("Nomi") == false) {
		connection.recive();
	}

	// Setup the first room
	connection.send_commande("LOOK --details", Commande::LOOK);
	while (room.setFirstRoom() == false) {
		connection.recive();
	}

	// TextBoxManager::access().addTextBox<AutoTextBox>("Test Cedric"); // <-- textBox exemple

    while (!WindowShouldClose())
    {
		connection.recive();

		camera.update(room.getCurrentRoom());
		TextBoxManager::access().updatedTextBoxes();

		room.updateRoom();
		data.user->debug_orientation();
		if (TextBoxManager::access().boxQueuEmpty()){
			if (hud.isEnable() == false) {
				data.user->update();
			}
			hud.update();
		}
		
		chris.update();

        BeginDrawing();
            ClearBackground(BLACK);

			BeginMode2D(*camera.getCamera());
			{
				room.drawRoom(&camera);
				data.user->onDraw();
				data.user->draw_foot();

				chris.onDraw();
			}
			EndMode2D();

			hud.drawMainHUD();
			TextBoxManager::access().drawTextBoxes();

        EndDrawing();

		connection.clearEvents();
    }

	UnloadAssets(assets);
    CloseWindow();
}


int main(int argc, char** argv) {
	WorldConfig world_config;
	if (gui_parser(world_config) == 0)
	{
		graphic(world_config, argc, argv);
		return (0);
	}
	return (1);
}

void	debugEvent(ServerLink &connection, EventType type) {
	if (connection.hasEvent(type) == true) {
		for (auto evt_data: connection.getEvent(type)) {
			std::cout << "\nEVT REPLY("<< event_to_string(type) << ") = [" << evt_data->raw << "\n";
			std::cout << "DATA PARSED:\n";
			for (auto data_parsed: evt_data->data) {
				std::cout << "	" << data_parsed << "\n";
			}
			std::cout << "\n";
		}
	}
}
