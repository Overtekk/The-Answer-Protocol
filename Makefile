# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nbuchy <nbuchy@student.42lehavre.fr>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/14 10:15:36 by roandrie          #+#    #+#              #
#    Updated: 2026/12/11 15:01:43 by nbuchy           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# --------------- #
#    VARIABLES    #
# --------------- #

SERVER_NAME	=	tap_server
CLI_CLIENT	=	tap_cli_client
GUI_CLIENT	=	tap_gui_client

BUILD_DIR = build

SUBMODULE_DIRS	= libraries/raylib libraries/raytmx libraries/hoxml libraries/yaml-cpp libraries/json libraries/linenoise

# --------------- #
#      RULES      #
# --------------- #

.PHONY:		all server cli_client gui_client clean fclean re $(SERVER_NAME) $(CLI_CLIENT) $(GUI_CLIENT) \
			run_server run_gui run_cli devserv devcli devgui \
			clear_screen
.SILENT:

all:	git_absolute $(SERVER_NAME) $(CLI_CLIENT) $(GUI_CLIENT)

server:	git_absolute $(SERVER_NAME)

cli_client:	git_absolute $(CLI_CLIENT)

gui_client:	git_absolute $(GUI_CLIENT)

run_server:
			./$(SERVER_NAME)

run_cli: clear_screen
			./$(CLI_CLIENT)

run_gui: clear_screen
			./$(GUI_CLIENT)

devserv: server run_server

devcli: clear_screen cli_client run_cli

devgui: clear_screen gui_client run_gui

git_absolute:
			@missing=0; \
			for dir in $(SUBMODULE_DIRS); do \
				if [ ! -f "$$dir/CMakeLists.txt" ]; then \
					missing=1; \
					break; \
				fi; \
			done; \
			if [ $$missing -eq 1 ]; then \
				echo "$(BRED)Downloading missing libraries...$(RESET)"; \
				git submodule update --init --recursive; \
			else \
				echo "$(BLUE)All libraries found$(RESET)"; \
			fi

clear_screen:
			clear

$(BUILD_DIR)/build.ninja	$(BUILD_DIR)/Makefile:
				@mkdir -p $(BUILD_DIR)
				@echo "$(YELLOW)Configuring CMake in $(BUILD_DIR)...$(RESET)"
				cmake -B $(BUILD_DIR) -S .

$(SERVER_NAME):	$(BUILD_DIR)/Makefile
				@echo "$(CYAN)Building $(SERVER_NAME)...$(RESET)"
				cmake --build $(BUILD_DIR) --target $(SERVER_NAME)
				@echo "$(BGREEN)$(SERVER_NAME) Done!$(RESET)"

$(CLI_CLIENT):	$(BUILD_DIR)/Makefile
				@echo "$(CYAN)Building $(CLI_CLIENT)...$(RESET)"
				cmake --build $(BUILD_DIR) --target $(CLI_CLIENT)
				@echo "$(BGREEN)$(CLI_CLIENT) Done!$(RESET)"

$(GUI_CLIENT):	$(BUILD_DIR)/Makefile
				@echo "$(CYAN)Building $(GUI_CLIENT)...$(RESET)"
				cmake --build $(BUILD_DIR) --target $(GUI_CLIENT)
				@echo "$(BGREEN)$(GUI_CLIENT) Done!$(RESET)"

clean:
			@if [ -d "$(BUILD_DIR)" ]; then \
				echo "$(MAGENTA)Cleaning build artifacts...$(RESET)"; \
				cmake --build $(BUILD_DIR) --target clean 2>/dev/null || true; \
			fi

fclean:	clean
		@echo "$(BRED)Full cleanup (removing $(BUILD_DIR) and binaries)...$(RESET)"
		rm -rf $(BUILD_DIR)
		rm -f $(SERVER_NAME) $(CLI_CLIENT) $(GUI_CLIENT)
		@echo "$(GREEN)Clean complete.$(RESET)"

re:		fclean all

# --------------- #
#     COLORS      #
# --------------- #

BLUE		:=		$(shell printf '\033[96m')
MAGENTA		:=		$(shell printf '\033[35m')
GREEN		:=		$(shell printf '\033[32m')
CYAN		:=		$(shell printf '\033[36m')
YELLOW		:=		$(shell printf '\033[93m')
BOLD		:=		$(shell printf '\033[1m')
BGREEN		:=		$(shell printf '\033[92m')
BRED		:=		$(shell printf '\033[91m')
BMAGENTA	:=		$(shell printf '\033[95m')
UNDERLINE	:=		$(shell printf '\033[4m')
ITALIC		:=		$(shell printf '\033[3m')
RESET		:=		$(shell printf '\033[0m')
