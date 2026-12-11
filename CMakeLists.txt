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
	src/server/protocol/TCP_responses.cpp
	src/items/Item.cpp
	src/items/ItemWeapon.cpp
	src/items/ItemKey.cpp
	src/items/ItemConsumable.cpp
	src/entities/Entity.cpp
	src/entities/Player.cpp
	src/entities/NPC.cpp
	src/entities/NPCShop.cpp
	src/entities/Enemy.cpp
	src/entities/Boss.cpp
	src/rooms/Room.cpp
	src/utils/print.cpp
	src/utils/logs.cpp
	src/utils/enum_convert.cpp
)

set(SERVER_MAIN		src/main.cpp)
set(CLI_MAIN		src/cli/cli_main.cpp)
set(GUI_MAIN		src/gui/gui_main.cpp)

set(SERVER_SOURCES 	${SERVER_MAIN}	${COMMON_SOURCES}
	src/server/parser/parser.cpp
	src/server/manager/GasterManager.cpp
	src/server/TCP_event.cpp
	src/server/tcp_socket.cpp
	src/server/tcp_session.cpp
	src/server/tcp_server.cpp
	src/server/command_handler.cpp
	src/server/logger.cpp
	src/core/QuestManager.cpp
	src/core/DialogueManager.cpp
	src/core/CombatManager.cpp
	src/core/ShopManager.cpp
	src/core/CombatBehavior.cpp
	src/core/DefaultBehavior.cpp
	src/core/custom_combat_behavior/VirovirokunBehavior.cpp
	src/config/enemy_template.cpp
	src/utils/files.cpp
	src/utils/random.cpp
)

set(CLI_SOURCES	${CLI_MAIN}
	src/server/connect_client.cpp
	src/server/tcp_socket.cpp
	src/server/protocol/TCP_responses.cpp
	src/utils/print.cpp
	libraries/linenoise/linenoise.c
)

set(GUI_SOURCES	${GUI_MAIN}	${COMMON_SOURCES}
	src/server/connect_client.cpp
	src/server/tcp_socket.cpp
	src/server/protocol/TCP_responses.cpp
	src/gui/connection/ServerLink.cpp
	src/gui/parser/gui_parser.cpp
	src/gui/data/Loaders/AssetsLoader.cpp
	src/gui/data/Loaders/AssetsUnloader.cpp
	src/gui/data/VisualWorldState.cpp
    src/gui/entities/VisualEntity.cpp
	src/gui/entities/VisualPlayer.cpp
	src/gui/entities/User.cpp
	src/gui/Items/VisualItem.cpp
	src/gui/Items/VisualItemConsumable.cpp
	src/gui/Items/VisualItemKey.cpp
	src/gui/Items/VisualItemWeapon.cpp
	src/gui/Items/VisualItemInRoom.cpp
	src/gui/rooms/RoomManager.cpp
	src/gui/rooms/VisualRoom.cpp
	src/gui/Animation.cpp
	src/gui/GameCamera.cpp
	src/gui/utils/VisualUtils.cpp
	src/gui/HUD/TextBoxs/TextBoxManager.cpp
	src/gui/HUD/TextBoxs/TextBoxInterface.cpp
	src/gui/HUD/TextBoxs/WaitingTextBox.cpp
	src/gui/HUD/TextBoxs/AutoTextBox.cpp
	src/gui/HUD/TextBoxs/ItemPickTextBox.cpp
	src/gui/HUD/TextBoxs/yes_no_text_box.cpp
	src/gui/HUD/MainHUD.cpp
	src/gui/HUD/submenu/SubmenuInterface.cpp
	src/gui/HUD/submenu/ItemSubmenu.cpp
	src/gui/HUD/submenu/EquipSubmenu.cpp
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
