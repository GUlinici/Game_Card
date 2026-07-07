CC = gcc

CFLAGS = -std=c99 -Wall -Wextra

FINAL_EXEC = LovelyCardGame

HOME_DIR = ${CURDIR}

SOURCE_DIR = src

BUILD_DIR = build

OBJECTS_DIR = objects

help:
	@echo ""
	@echo "make info"
	@echo "This command shows all the directories, location of this project, flags and compiler used"
	@echo "make project"
	@echo "This command deletes all old objects and executable, it compiles objects, it links them and it executes the executable file."
	@echo "make build"
	@echo "This command deletes all old objects and executable, it compiles objects and it links them."
	@echo "make clean"
	@echo "This command deletes all old objects and executable."
	@echo "make start"
	@echo "This command executes the executable file if it exists."


# read all important directories and compiler
info:
	@echo ""
	@echo "Compiler: $(CC) $(CFLAGS)"
	@echo "Home project: $(HOME_DIR)"
	@echo "Source dir: $(SOURCE_DIR)"
	@echo "Build dir: $(BUILD_DIR)"
	@echo "Objects dir: $(OBJECTS_DIR)"

# remove all object files and executable file
clean:
	@echo "Removing all object files"
	@del $(OBJECTS_DIR)\*.o
	@echo "Removing exec file"
	@del $(BUILD_DIR)\$(FINAL_EXEC).exe


project: build start

build: clean src Main_o mv_objects linking

start:
	@.\$(BUILD_DIR)\$(FINAL_EXEC).exe

mv_objects:
	@move *.o $(OBJECTS_DIR)\

linking:
	@$(CC) $(CFLAGS) .\$(OBJECTS_DIR)\main.o	.\$(OBJECTS_DIR)\bot.o 	.\$(OBJECTS_DIR)\cards.o 	.\$(OBJECTS_DIR)\players.o -o LovelyCardGame.exe
	@move LovelyCardGame.exe $(BUILD_DIR)\

Main_o:
	@echo "compiling main.c"
	@$(CC) $(CFLAGS) -c $(SOURCE_DIR)\main.c

src: logic_dir

logic_dir: card_dir player_dir bot_dir

card_dir:
	@echo "compiling cards.c"
	@$(CC) $(CFLAGS) -c $(SOURCE_DIR)\logic\card\cards.c

player_dir:
	@echo "compiling players.c"
	@$(CC) $(CFLAGS) -c $(SOURCE_DIR)\logic\player\players.c

bot_dir:
	@echo "compiling bot.c"
	@$(CC) $(CFLAGS) -c $(SOURCE_DIR)\logic\bot\bot.c
