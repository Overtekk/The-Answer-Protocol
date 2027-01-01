cmake_minimum_required(VERSION 3.16)
project(The_Answer_Protocol VERSION 1.0 LANGUAGES C CXX)

# Version
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 11)
# Norm
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Binaries on root
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}")
# Export commands for VSCODE
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#Disable examples and tests from submodules
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
set(JSON_BuildTests OFF CACHE BOOL "" FORCE)

# Dependencies
find_package(Threads REQUIRED)
add_subdirectory(libraries/raylib)
add_subdirectory(libraries/yaml-cpp)
add_subdirectory(libraries/json)

# Config
add_library(project_warnings INTERFACE)
target_compile_options(project_warnings INTERFACE -g -Wall -Wextra -Werror)
target_include_directories(project_warnings INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/includes>
)

# -------------#
#   Variables
# -------------#

set(COMMON_SOURCES
	src/server/protocol/tcp_responses.cpp
	src/items/item.cpp
	src/items/item_weapon.cpp
	src/items/item_key.cpp
	src/items/item_consumable.cpp
	src/entities/entity.cpp
	src/entities/player.cpp
	src/entities/npc.cpp
	src/entities/npc_shop.cpp
	src/entities/enemy.cpp
	src/entities/boss.cpp
	src/rooms/room.cpp
	src/utils/print.cpp
	src/utils/logs.cpp
	src/utils/enum_convert.cpp
	src/utils/utils.cpp
	src/utils/random.cpp
)

set(SERVER_MAIN		src/main.cpp)
set(CLI_MAIN		src/cli/cli_main.cpp)
set(GUI_MAIN		src/gui/gui_main.cpp)

set(SERVER_SOURCES 	${SERVER_MAIN}	${COMMON_SOURCES}
	src/server/parser/parser.cpp
	src/server/manager/gaster_manager.cpp
	src/server/manager/gaster_actions.cpp
	src/server/manager/gaster_combat.cpp
	src/server/manager/gaster_dialogues.cpp
	src/server/manager/gaster_quests.cpp
	src/server/manager/gaster_shop.cpp
	src/server/manager/gaster_social.cpp
	src/server/manager/gaster_world.cpp
	src/server/tcp_event.cpp
	src/server/tcp_socket.cpp
	src/server/tcp_session.cpp
	src/server/tcp_server.cpp
	src/server/command_handler/command_handler.cpp
	src/server/command_handler/command_parsing.cpp
	src/server/command_handler/commands_game.cpp
	src/server/command_handler/commands_combat.cpp
	src/server/command_handler/commands_shop.cpp
	src/server/command_handler/commands_login.cpp
	src/server/logger.cpp
	src/core/quest_manager.cpp
	src/core/dialogue_manager.cpp
	src/core/combat_manager.cpp
	src/core/shop_manager.cpp
	src/core/combat_behavior.cpp
	src/core/default_behavior.cpp
	src/core/custom_combat_behavior/virovirokun_behavior.cpp
	src/core/custom_combat_behavior/maus_behavior.cpp
	src/core/custom_combat_behavior/kawkaw_behavior.cpp
	src/core/custom_combat_behavior/swatchlings_behavior.cpp
	src/core/custom_combat_behavior/guard_dog_behavior.cpp
	src/core/custom_combat_behavior/k_round_behavior.cpp
	src/core/custom_combat_behavior/queen_behavior.cpp
	src/config/enemy_template.cpp
	src/utils/files.cpp
)

set(CLI_SOURCES	${CLI_MAIN}
	src/cli/cli_display.cpp
	src/cli/cli_input.cpp
	src/cli/cli_mode.cpp
	src/server/connect_client.cpp
	src/server/tcp_socket.cpp
	src/server/protocol/tcp_responses.cpp
	src/utils/print.cpp
	libraries/linenoise/linenoise.c
)

set(GUI_SOURCES	${GUI_MAIN}	${COMMON_SOURCES}
	src/server/connect_client.cpp
	src/server/tcp_socket.cpp
	src/server/protocol/tcp_responses.cpp
	src/gui/connection/server_link.cpp
	src/gui/connection/event_struct.cpp
	src/gui/parser/gui_parser.cpp
	src/gui/data/Loaders/assets_loader.cpp
	src/gui/data/Loaders/assets_unloader.cpp
	src/gui/data/visual_worldstate.cpp
    src/gui/entities/visual_entity.cpp
	src/gui/entities/visual_player.cpp
	src/gui/entities/user.cpp
	src/gui/Items/visual_item.cpp
	src/gui/Items/visual_item_consumable.cpp
	src/gui/Items/visual_item_key.cpp
	src/gui/Items/visual_item_weapon.cpp
	src/gui/Items/visual_item_in_room.cpp
	src/gui/rooms/room_manager.cpp
	src/gui/rooms/visual_room.cpp
	src/gui/animation.cpp
	src/gui/game_camera.cpp
	src/gui/utils/visual_utils.cpp
	src/gui/HUD/TextBoxs/text_box_manager.cpp
	src/gui/HUD/TextBoxs/text_box_interface.cpp
	src/gui/HUD/TextBoxs/waiting_text_box.cpp
	src/gui/HUD/TextBoxs/auto_text_box.cpp
	src/gui/HUD/TextBoxs/item_pick_text_box.cpp
	src/gui/HUD/TextBoxs/yes_no_text_box.cpp
	src/gui/HUD/main_hud.cpp
	src/gui/HUD/submenu/submenu_interface.cpp
	src/gui/HUD/submenu/item_submenu.cpp
	src/gui/HUD/submenu/equip_submenu.cpp
	src/utils/files.cpp
)

# -------------#
#  Executables
# -------------#

# 1. Server TCP
add_executable(tap_server ${SERVER_SOURCES})
target_link_libraries(tap_server PRIVATE
    project_warnings
    Threads::Threads
    yaml-cpp
    nlohmann_json::nlohmann_json
)

# 2. Client CLI
add_executable(tap_cli_client ${CLI_SOURCES})
target_include_directories(tap_cli_client PRIVATE libraries/linenoise)
target_link_libraries(tap_cli_client PRIVATE
    project_warnings
)

# 3. Client GUI
add_executable(tap_gui_client ${GUI_SOURCES})
target_include_directories(tap_gui_client PRIVATE
	libraries/hoxml
    libraries/raytmx
)
target_link_libraries(tap_gui_client PRIVATE
    project_warnings
    Threads::Threads
	yaml-cpp
    nlohmann_json::nlohmann_json
    raylib
)
