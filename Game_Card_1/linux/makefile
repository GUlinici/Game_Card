CC = gcc

CFLAGS = -std=c99 -Wall -Wextra

FINAL_EXEC = LovelyCardGame

HOME_DIR = ${CURDIR}

SOURCE_DIR = src

BUILD_DIR = build

OBJECTS_DIR = objects

help:
	@echo "\n"
	@echo "make info\n"
	@echo "This command shows all the directories, location of this project, flags and compiler used.\n\n"
	@echo "make project\n"
	@echo "This command deletes all old objects and executable, it compiles objects, it links them and it executes the executable file.\n\n"
	@echo "make build\n"
	@echo "This command deletes all old objects and executable, it compiles objects and it links them.\n\n"
	@echo "make clean\n"
	@echo "This command deletes all old objects and executable.\n\n"
	@echo "make start\n"
	@echo "This command executes the executable file if it exists.\n\n"


# read all important directories and compiler
info:
	@echo "\n"
	@echo "Compiler: $(CC) $(CFLAGS)\n"
	@echo "Home project: $(HOME_DIR)\n"
	@echo "Source dir: $(SOURCE_DIR)\n"
	@echo "Build dir: $(BUILD_DIR)\n"
	@echo "Objects dir: $(OBJECTS_DIR)\n"

# remove all object files and executable file
clean:
	@echo "Removing all object files"
	@find $(OBJECTS_DIR)/ -maxdepth 1 -type f -name "*.o" -delete
	@echo "Removing exec file"
	@find $(BUILD_DIR)/ -maxdepth 1 -type f -name "$(FINAL_EXEC)" -delete


project: build start

build: clean src Main_o mv_objects linking

start:
	@./$(BUILD_DIR)/$(FINAL_EXEC)

mv_objects:
	@mv *.o $(OBJECTS_DIR)/

linking:
	@$(CC) $(CFLAGS) $(OBJECTS_DIR)/*.o -o LovelyCardGame
	@mv LovelyCardGame $(BUILD_DIR)/

Main_o:
	@echo "compiling main.c"
	@$(CC) $(CFLAGS) -c $(SOURCE_DIR)/main.c

src: logic_dir

logic_dir: card_dir player_dir bot_dir

card_dir:
	@echo "compiling cards.c"
	@$(CC) $(CFLAGS) -c $(SOURCE_DIR)/logic/card/cards.c

player_dir:
	@echo "compiling players.c"
	@$(CC) $(CFLAGS) -c $(SOURCE_DIR)/logic/player/players.c

bot_dir:
	@echo "compiling bot.c"
	@$(CC) $(CFLAGS) -c $(SOURCE_DIR)/logic/bot/bot.c