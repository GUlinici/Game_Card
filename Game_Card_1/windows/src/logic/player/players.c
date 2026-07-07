/**
 * @file players.c
 * @brief Creation, insertion, printing and removal of players in a circular list.
 */
#include<stdlib.h>
#include<stdio.h>
#include<string.h>


#include "./players.h"
#include "./../card/cards.h"
#include "./../../customColors.h"

#define MAX_SIZE_PLAYER_NAME 16

bool check_input(char* input, int* converted) {

	bool valid = 0;
	int tmpInteger = 0;
	for (int i = 0; i < 5; i++) {
		if ((int)(input[i]) >= 48 && (int)(input[i]) <= 57) { /* legge solo caratteri tra 0 - 9 */
			tmpInteger += (int)(input[i]) - 48; /* 48 = ASCII decimal for 0 */
			tmpInteger = tmpInteger * 10;
			valid = 1;
		}
	}
	
	if (valid == 1) {
		tmpInteger = tmpInteger / 10;
		
		if (tmpInteger >= 0 && tmpInteger <= 20) {
			*converted = tmpInteger;
			return true;
		}
		printf("numero fuori dall'intervallo (0 - 20)\n");
		return false;
	}
	printf("input non valido!\n");
	return false;
}

/**
 * @brief Appends a *human* player at the end of the ring.
 *
 * @param namePlayer   Null‑terminated user‑provided name.
 * @param lifePlayers  Initial life points shared by all participants.
 * @warning The function terminates the program with @c EXIT_FAILURE if @c malloc fails.
 */
static void appendPlayer(char* namePlayer, int* lifePlayers) {

	struct player* newNode;

	newNode = (struct player*)malloc(sizeof(struct player));

	if (newNode == NULL) {
		printf("errore allocare struttura player\n");
		/* free listPlayers */
		listPlayers->prev->next = NULL;
		while (listPlayers != NULL) {
			struct player* freeNode;
			freeNode = listPlayers;

			listPlayers = listPlayers->next;
			free(freeNode);
		}
		exit(EXIT_FAILURE);
	}

	int j = 0;
	while (namePlayer[j] != '\0'){
		newNode->name[j] = namePlayer[j];
		j++;
	}

	newNode->lifes = *lifePlayers;
	newNode->covered_revealed = 0;
	newNode->must_be_revealed = 0;
	newNode->already_played = 0;
	newNode->type = PLAYER;
	
	
	/* set head first time */
	if (listPlayers == NULL){
		
		listPlayers = newNode;
		listPlayers->next = listPlayers;
		listPlayers->prev = listPlayers;
		return;
	}
	
	
	struct player* currentNode = listPlayers;
	struct player* endNode = currentNode;
	
	currentNode = currentNode->next;
	
	/* find last element of the list */
	while (currentNode->next != endNode) {
		currentNode = currentNode->next;
	}

	/* add new element at the end of the list */
	currentNode->next = newNode;
	newNode->prev = currentNode;
	newNode->next = listPlayers;
	listPlayers->prev = newNode;

}




void add_players(int* nPlayers, int* lifePlayers){

	for (int i = 0; i < *nPlayers; ++i){

		char namePlayer[MAX_SIZE_PLAYER_NAME];

		printf("Nome %d° giocatore\n", (i + 1));
		scanf("%s", namePlayer);
		
		appendPlayer(namePlayer, lifePlayers);
	}
}

/**
 * @brief Appends a bot to the circular list.
 *
 * @param botName    Static 5-char template filled with index.
 * @param difficulty Pointer to chosen difficulty.
 * @param lifePlayers Pointer to initial life points.
 */
static void appendBot(char* botName, int* difficulty, int* lifePlayers){

	struct player* newNode;

	newNode = (struct player*)malloc(sizeof(struct player));

	if (newNode == NULL) {
		printf("errore allocare struttura player\n");
		/* free listPlayers if it fails to allocate memory */
		listPlayers->prev->next = NULL;
		while (listPlayers != NULL) {
			struct player* freeNode;
			freeNode = listPlayers;
			
			listPlayers = listPlayers->next;
			free(freeNode);
		}
		exit(EXIT_FAILURE);
	}

	newNode->lifes = *lifePlayers;

	for (int j = 0; j < 6; ++j){
		newNode->name[j] = botName[j];
	}

	newNode->difficulty = *difficulty;
	newNode->covered_revealed = 0;
	newNode->must_be_revealed = 0;
	newNode->already_played = 0;
	newNode->type = BOT;

	/* set head if list is empty */
	if (listPlayers == NULL){
		listPlayers = newNode;
		listPlayers->next = newNode;
		listPlayers->prev = newNode;
		return;
	}

	struct player* currentNode = listPlayers;

	/* reach last element of the list */
	do{
		currentNode = currentNode->next;
	} while (currentNode->next != listPlayers);

	/* add new element at the end of the list */
	currentNode->next = newNode;
	newNode->prev = currentNode;
	newNode->next = listPlayers;
	listPlayers->prev = newNode;

}

void add_bots(int* nBots, int* lifePlayers) {
	
	for (int i = 0; i < *nBots; ++i){
		int difficulty = 0;
		bool valid = 0;

		printf("\nInserisci difficolta' per bot %d\n", (i + 1));

		do {
			char inputDifficulty[5];

			for (int j = 0; j < 5; ++j) {
				inputDifficulty[j] = ' ';
			}

			printf("\x1b[" ANSI_GREEN "m" "Facile     [1]" "\x1b[" ANSI_RESET "m\n");
			printf("\x1b[" ANSI_BRIGHT_YELLOW "m" "Normale    [2]" "\x1b[" ANSI_RESET "m\n");
			printf("\x1b[" ANSI_RED "m" "Difficile  [3]" "\x1b[" ANSI_RESET "m\n");
			scanf("%s", inputDifficulty);

			if (check_input(inputDifficulty, &difficulty)) {

				if (difficulty == 1) {
					printf("\nDifficolta' " "\x1b[" ANSI_GREEN "m" "FACILE" "\x1b[" ANSI_RESET "m" " impostato\n\n");
					difficulty = 1;
					valid = 1;
				} else if (difficulty == 2) {
					printf("\nDifficolta' " "\x1b[" ANSI_BRIGHT_YELLOW "m" "NORMALE" "\x1b[" ANSI_RESET "m" " impostato\n\n");
					difficulty = 2;
					valid = 1;
				} else if (difficulty == 3) {
					printf("\nDifficolta' " "\x1b[" ANSI_RED "m" "DIFFICILE" "\x1b[" ANSI_RESET "m" " impostato\n\n");
					difficulty = 3;
					valid = 1;
				} else {
					printf("La difficolta' non puo' essere < 1 oppure > 3\n\n");
				}
			}
			
		} while (valid != 1);
		
		char botName[] = "bot   ";

		if ( i < 9) {
			botName[4] = (char) (i + 1 + 48);
		} else {
			botName[4] = (char) (((int) ((i + 1) / 10)) + 48);
			botName[5] = (char) (((i + 1) % 10) + 48);
		}

		appendBot(botName, &difficulty, lifePlayers);
	}
}

void print_player(struct player* node) {

	printf("\nTurno di: %s\n\n", node->name);
	
	printf("Vite: %d\n", node->lifes);

	printf("Carta scoperta: ");
	print_card(&node->uncovered);
	printf("\n");

	printf("Carta coperta:  ");
	print_card(&node->covered);
	printf("\n");

}


void remove_players(struct player* head) {

	struct player* endNode = NULL;
	struct player* currentNode;

	currentNode = head;

	/* check the elements of the list
	 * if the lifes are <= 0 then it removes the element and frees it */
	
	do {

		if (currentNode->lifes > 0) {

			currentNode->already_played = 0;
			currentNode->must_be_revealed = 0;
			currentNode->covered_revealed = 0;
			currentNode->covered = 0;
			currentNode->uncovered = 0;
			
			if (endNode == NULL) {
				endNode = currentNode;
			}
			currentNode = currentNode->next;

		} else { /* player life <= 0 */
			
			currentNode->prev->next = currentNode->next;
			currentNode->next->prev = currentNode->prev;

			struct player* freeNode = currentNode;
			currentNode = currentNode->next;
			free(freeNode);
		}

	} while (currentNode != endNode);

	listPlayers = endNode;

}
