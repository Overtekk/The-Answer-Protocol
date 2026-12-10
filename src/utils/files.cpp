/* *********************************************************************** */
/*                                                                         */
/*                                                     :::      ::::::::   */
/* files.cpp                                         :+:      :+:    :+:   */
/*                                                 +:+ +:+         +:+     */
/* By: roandrie <roandrie@student.42lehavre.fr   +#+  +:+       +#+        */
/*                                             +#+#+#+#+#+   +#+           */
/* Created: 2026/10/05 10:23:50 by roandrie        #+#    #+#              */
/* Updated: 2026/10/05 13:26:04 by roandrie        ###   ########.fr       */
/*                                                                         */
/* *********************************************************************** */

# include <string>

# include "yaml-cpp/yaml.h"
# include "config/config_messages.h"
# include "utils/utils.h"


// Try to load a YAML file.
YAML::Node load_file(const std::string& filepath) {
	YAML::Node root;
	try {
		root = YAML::LoadFile(filepath);
		if (root.IsNull()) {
			print_log_error("Files", ERR_EMPTY_FILE);
		}
	}
	catch (const YAML::Exception& e) {
		print_log_error("Files", e.what());
		return root;
	}
	return root;
}
