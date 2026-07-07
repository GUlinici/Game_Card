#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>

#include "./logic/player/players.h"
#include "./logic/card/cards.h"
#include "./logic/bot/bot.h"
#include "./customColors.h"

struct player* listPlayers;

// --------------------    ONLY FOR DEBUG    ------------------------

void print_game_stats(struct player* tmpHead, int* lifes_on_field){

	struct player* currentNode = tmpHead;
	struct player* endNode = 0;

	printf("\n\n----------- DEBUG ----------\n");

	printf("\nlifes_on_field: %d\n", *lifes_on_field);
	while (currentNode != endNode) {
		endNode = tmpHead;
		printf("PLAYER\n");
		printf("name: %s\n", currentNode->name);
		printf("lifes: %d\n", currentNode->lifes);
		printf("covered revealed: %d\n", currentNode->covered_revealed);
		printf("must_be_revealed: %d\n", currentNode->must_be_revealed);
		printf("uncovered: " );
		print_card(&currentNode->uncovered);
		printf("\n");
		printf("covered: " );
		print_card(&currentNode->covered);
		printf("\n");
		printf("2 prev player: %s\n", currentNode->prev->prev->name);
		printf("prev player: %s\n", currentNode->prev->name);
		printf("next player: %s\n", currentNode->next->name);
		printf("2 next player: %s\n", currentNode->next->next->name);

		printf("\n\n");
		currentNode = currentNode->next; 
	}
	printf("----------------------------\n\n");
	fflush(stdout);
}

// ------------------------------------------------------------------


bool winCondition(struct player* list) {

	if (list == list->next || list == NULL) {
		return true;
	}

	return false;
}


int main(void) {
	
	listPlayers = NULL;
	int deck[DECK_SIZE];

	/* initilize cards of the deck */
	for (int i = 0; i < DECK_SIZE; ++i) {
		deck[i] = i;
	}

	int lifes_on_field;
	lifes_on_field = 0;

	/* start input values section  */

	int nPlayers = 0;
	int nBots = 0;
	int lifePlayers = 0;
	char inputValue[5];

	for (int i = 0; i < 5; ++i) {
		inputValue[i] = '\0';
	}
	printf("\nBenvenuto su LovelyCardGame!\n\n");
	
	int startGame;

	do {
		startGame = 1;
		printf("Vite iniziali per tutti i giocatori/bot [1 - 20]\n");
		do {
			scanf("%s", inputValue);

		} while (check_input(inputValue, &lifePlayers) == 0);

		if (lifePlayers < 1) {
			printf("La vita inziale per ogni giocatore non puo' essere < 1\n");
			startGame = 0;
		}
	} while (startGame != 1);

	do {
		for (int i = 0; i < 5; ++i) {
		inputValue[i] = '\0';
		}
		startGame = 1;
		printf("Inserisci numero giocatori (0 - 20)\n");
		do {
			scanf("%s", inputValue);

		} while (check_input(inputValue, &nPlayers) == 0);

		for (int i = 0; i < 5; ++i) {
		inputValue[i] = '\0';
		}

		printf("Inserisci numero bot (0 - %d)\n", MAX_PLAYERS - nPlayers);
		do {
			scanf("%s", inputValue);

		} while (check_input(inputValue, &nBots) == 0);

		if ((nPlayers + nBots) < 2 || (nPlayers + nBots) > 20) {
			printf("La somma dei giocatori e dei bots sono fuori dall'intervallo (2 - 20)\n");
			printf("Inserire di nuovo i dati\n\n");
			startGame = 0;
		}
	} while (startGame != 1);
	
	add_players(&nPlayers, &lifePlayers);
	
	add_bots(&nBots, &lifePlayers);
	
	/* end input values section */

	
	/* set up seed for "rand()" */
	srand(time(NULL));
	
	int startPlayer;
	startPlayer = rand() % (nPlayers + nBots);
	
	/* set the start player as head of "listPlayers" */
	for (int i = 0; i < startPlayer; ++i) {
		listPlayers = listPlayers->next;
	}
	
	/* game variables */
	bool winner = 0;
	int nRounds = 0;
	
	/* this "do while" simulates the rounds of the game */
	do {
		nRounds++;
		
		deck_shuffle(deck);
		give_cards(listPlayers, deck);
		
		struct player* currentNode = listPlayers;

		/* this "do while" iterates each player each round*/
		do {
			currentNode->already_played = 1;
			print_player(currentNode);
			printf("\n");

			if (currentNode->lifes <= 0) {
				printf("\x1b[" ANSI_CYAN "m");
				printf("Nessun effetto viene attivato perche' ha 0 vite!");
				printf("\x1b[" ANSI_RESET "m");
				currentNode = currentNode->next;
				continue;
			}

			printf("Applica effetto della carta scoperta:\n");
			apply_effect(currentNode, &currentNode->uncovered, &lifes_on_field);
			if (currentNode->must_be_revealed == 0) {

				if (currentNode->type == 0) { /* se sei un giocatore */
					int warningMessagge = 0;
					int choice = 0;

					while (choice != 1) {
						printf("\nVuoi attivare la carta coperta?\n");
						printf("[si, no, info]\n");

						char answer[5];

						scanf("%s", answer);

						if (strcmp(answer, "si") == 0) {
							if ((currentNode->lifes == 1 &&
								 ((currentNode->covered == 0 || currentNode->covered == 7) || /* se la carta coperta è A o J */
								   (currentNode->next->next != currentNode && currentNode->covered == 8))) && /* se la carta coperta è Q e il secondo giocatore successivo non sei tu */
								 warningMessagge == 0) 
							{
								printf("\nSei sicuro? Arriveresti a 0 vite se tu scoprissi la carta coperta\n");
								warningMessagge = 1;
							} else { /* se hai vite > 1 o se rispondi si dopo il warningMessagge */
								choice = 1;
								currentNode->covered_revealed = 1;
								printf("attivo la carta\n");
								apply_effect(currentNode, &currentNode->covered, &lifes_on_field);
							}
						} else if (strcmp(answer, "no") == 0) {
							choice = 1;
							printf("non attivo la carta\n");
						} else if (strcmp(answer, "info") == 0) {
							print_info_card(&currentNode->covered);
						} else {
							printf("input non valido\n");
						}
					}

				} else { /* se sei un bot */
						if (botThink(&currentNode->covered, &currentNode->difficulty, &currentNode->lifes, &lifes_on_field)) {
							printf("\n\x1b[" ANSI_GREEN "m");
							printf("Bot attiva la carta coperta!\n");
							printf("\x1b[" ANSI_RESET "m");
							apply_effect(currentNode, &currentNode->covered, &lifes_on_field);
						} else {
							printf("\n\x1b[" ANSI_RED "m");
							printf("Bot NON attiva la carta coperta!\n");
							printf("\x1b[" ANSI_RESET "m");
						}
						
				}
			} else { /* if "must_be_revealed" is true, it applies the effect */
				currentNode->covered_revealed = 1;
				apply_effect(currentNode, &currentNode->covered, &lifes_on_field);
			}

			// print_game_stats(listPlayers, &lifes_on_field);  // DEBUG
			currentNode = currentNode->next;

		} while (currentNode != listPlayers);
		
		printf("\n\x1b[" ANSI_YELLOW "m");
		printf("------------------- ROUND %d ------------------", nRounds);
		printf("\x1b[" ANSI_RESET "m\n\n");

		remove_players(listPlayers);

		winner = winCondition(listPlayers);

	} while (winner != 1);

	if (listPlayers != NULL) {
		printf("Congratulazioni %s, hai VINTO!\n", listPlayers->name);
		free(listPlayers);
	} else {
		printf("Nessuno vince, i partecipanti si sono eliminati a vicenda!\n");
	}
	
	return EXIT_SUCCESS;
}