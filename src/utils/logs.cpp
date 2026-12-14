/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logs.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 12:16:02 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/10 10:47:16 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <iostream>
# include <iomanip>
# include <chrono>
# include <ctime>
# include <sstream>
# include <fstream>
# include <filesystem>

# include "utils/colored_text.h"
# include "utils/utils.h"
# include "config/config.hpp"


enum class LogLevel { INFO, WARN, ERROR };
// Global variable to write on a file
static std::ofstream	g_log_file;


/// === Return the current time in format DD/MM/YYYY-HS/MM/SS/MS ===
static std::string	make_timestamp(const char* format, char ms_separator) {
	auto now = std::chrono::system_clock::now();
	std::time_t time = std::chrono::system_clock::to_time_t(now);

	std::tm local_tm{};
	if (localtime_r(&time, &local_tm) == nullptr)
		return "00/00/0000-00:00:00.000";

	auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count() % 1000;

	std::ostringstream out;
	out << std::put_time(&local_tm, format) << ms_separator << std::setfill('0') << std::setw(3) << ms;

	return out.str();
}


// === Replace control characters (newline, ESC...) by '?' so a client can't fake log lines or colors ===
static std::string	sanitize(const std::string& text) {
	std::string clean = text;
	for (char& c : clean) {
		if (static_cast<unsigned char>(c) < 0x20 || c == 0x7f)
			c = '?';
	}
	return clean;
}


// === Write the current log (timestamp, log level, message) and print it ===
static void	write_log(LogLevel level, const std::string& source, const std::string& msg) {
	std::string	log_name;
	std::string	log_color;

	// Get the log level text and color
	switch (level) {
		case	LogLevel::INFO:		log_name = "INFO";	log_color = GRY; break;
		case	LogLevel::WARN:		log_name = "WARN";	log_color = YEL; break;
		case	LogLevel::ERROR:	log_name = "ERROR";	log_color = RED; break;
	}

	// Construct the log line
	// A log without source is a general server log: "[LOG] [INFO] [date]: message"
	std::string line = "[LOG] [" + log_name + "] [" + make_timestamp("%d/%m/%Y-%H:%M:%S", '.') + "]: ";
	if (!source.empty())
		line += "[" + sanitize(source) + "] > ";
	line += sanitize(msg);

	// Send it to the server
	if (level == LogLevel::INFO)
		std::cout << log_color << line << RESET << "\n";
	else
		std::cerr << log_color << line << RESET << "\n";

	// Write the log in the log file
	if (g_log_file.is_open())
		g_log_file << line << std::endl;
}


// === PUBLIC LOGS FUNCTIONS ===
// Print a log message of level INFO
void	print_log(const std::string& source, const std::string& msg) {
	write_log(LogLevel::INFO, source, msg);
}


// Print a log message of level WARN
void	print_log_warn(const std::string& source, const std::string& msg) {
	write_log(LogLevel::WARN, source, msg);
}


// Print a log message of level ERROR
void	print_log_error(const std::string& source, const std::string& msg) {
	write_log(LogLevel::ERROR, source, msg);
}


// Init the log, create the folder and open it
bool	log_init() {
	std::error_code ec;

	// Check if dir exist, otherwise create it
	if (!std::filesystem::is_directory(LOG_DIR))
		std::filesystem::create_directory(LOG_DIR, ec);

	// Create the file path
	std::string path = std::string(LOG_DIR) + "/server_" +  make_timestamp("%Y-%m-%d_%H-%M-%S", '-') + ".log";

	// Open and return the file
	g_log_file.open(path);
	return g_log_file.is_open();
}
