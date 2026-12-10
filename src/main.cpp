/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 11:28:25 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 10:51:17 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <iostream>
# include <cstdlib>
# include <exception>
# include <yaml-cpp/yaml.h>

# include "server/manager/GasterManager.hpp"
# include "server/CommandHandler.hpp"
# include "server/TCPServer.hpp"
# include "server/TCPEvent.hpp"
# include "config/config.hpp"
# include "config/config_messages.h"
# include "utils/server.h"
# include "utils/utils.h"
# include "utils/parser.h"


int main() {
	// Init the log
	if (!log_init()) {
		print_error("Cannot create the log file.");
		return EXIT_FAILURE;
	}

	// Check if world data file is valid or exist.
	YAML::Node root = load_file(DATA_PATH);
	if (root.IsNull()) {
		print_log_error("", LOAD_FILE_FAILED);
		return EXIT_FAILURE;
	}
	// Parsing of the world data.
	WorldConfig world_data;
	if (!parse_file(root, world_data)) {
		print_log_error("", LOG_INVALID_DATA);
		return EXIT_FAILURE;
	}

	// Create the manager.
	GasterManager gaster(world_data);

	TCPEvent	evt_handler(gaster);

	CommandHandler	cmd_handler(gaster, evt_handler);


	// Create the server (it can throw if the port is already used for example).
	try {
		TCPServer server(SERVER_PORT, cmd_handler, evt_handler);
		std::cout << SERVER_LISTENING_PORT << SERVER_PORT << "...\n";
		std::cout << SERVER_LISTENING_MSG;
		print_log("", logServerOpened("0.0.0.0", SERVER_PORT));
		server.run();
	}
	catch (const std::exception& e) {
		print_log_error("", std::string(LOG_SERVER_START_FAILED) + e.what());
		return EXIT_FAILURE;
	}

	print_log("", LOG_SERVER_STOPPED);
	return 0;
}
