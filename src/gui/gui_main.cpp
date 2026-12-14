/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gui_main.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 12:13:57 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/14 14:43:05 by nbuchy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# define HOXML_IMPLEMENTATION
# define RAYTMX_IMPLEMENTATION
# include "raytmx.h"

# include <string>
# include <poll.h>
# include <csignal>
# include <iostream>

# include "raylib.h"
# include "gui/HUD/TextBoxs/TextBoxManager.hpp"
# include "gui/HUD/MainHUD.hpp"
# include "gui/connection/ServerLink.hpp"
# include "gui/rooms/RoomManager.hpp"
# include "gui/data/VisualWorldState.hpp"
# include "gui/GameCamera.hpp"
# include "gui/entities/User.hpp"
# include "config/LoadedAssets.hpp"
# include "config/config.hpp"
# include "config/config_messages.h"
# include "utils/parser.h"
# include "utils/gui.h"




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

	ServerLink			connection(argc, argv, true);

	LoadedAssets		assets;
	LoadAssets(world_config, assets);
	VisualWorldState	data("Kris", assets.sprites.at("player"), std::make_tuple(19, 38), 1.0f, assets);
	RoomManager			room(data, connection, data.user.get());
	// initiat the texture for the singleton TextBoxManager Class
	TextBoxManager::access().loadAssets(assets);
	
	connection.send_commande("CONNECT Nomi", Commande::CONNECT);
	
	data.user->giveRoomManager(&room);
	data.user->setPos(Vector2 {400, 225});
	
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

        BeginDrawing();
            ClearBackground(BLACK);

			BeginMode2D(*camera.getCamera());
			{
				room.drawRoom(&camera);
				data.user->onDraw();
				data.user->draw_foot();
			}
			EndMode2D();

			hud.drawMainHUD();
			TextBoxManager::access().drawTextBoxes();

        EndDrawing();
    }

	UnloadAssets(assets);
    CloseWindow();
}


// static void print_server_sends(ServerLink &connection)
// {
// 	while(connection.lines.empty() == false) {
// 		std::cout << "--> " << connection.lines.front() << "\n";
// 		connection.lines.pop();
// 	}
// }


int main(int argc, char** argv) {
	WorldConfig world_config;
	if (gui_parser(world_config) == 0)
	{
		graphic(world_config, argc, argv);
		return (0);
	}
	return (1);
}

