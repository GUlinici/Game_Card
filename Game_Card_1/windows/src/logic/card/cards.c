/**
 * @file cards.c
 * @brief Implementation of deck utilities and card effects.
 */

#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

#include "cards.h"
#include "./../player/players.h"
#include "./../../customColors.h"


void deck_shuffle(int* deck){ //Fisher-Yates alghoritm
  	for(int i = DECK_SIZE-1; i > 0; i--){ //from 39 to 0
    	int j = rand() % (i + 1); //random index beetween 0 and 1
    	int tmp = deck[i];
    	deck[i] = deck[j];
    	deck[j] = tmp;
  	}
}


void print_card(int* card) {

	int number;
	number = *card % 10;

	int seed;
	seed = (int)(*card / 10);

	printf("\x1b[");
	printf(ANSI_WHITE_BACKGROUND);
	printf(";");

	switch (seed) {
		case 0:
		case 3:
			printf(ANSI_RED);
			break;
		case 1:
		case 2:
			printf(ANSI_BLACK);
			break;
	default:
		break;
	}

	printf("m");
	printf(" ");

	switch (number) {
		case 0:
			printf("A");
			break;
		case 7:
			printf("J");
			break;
		case 8:
			printf("Q");
			break;
		case 9:
			printf("K");
			break;
	
	default:
	printf("%d", number + 1);
		break;
	}
	printf(" ");
	switch (seed) {
		case 0:
			printf("cuori");
			break;
		case 1:
			printf("picche");
			break;
		case 2:
			printf("fiori");
			break;
		case 3:
			printf("quadri");
			break;
	default:
		break;
	}
	printf(" ");
	printf("\x1b[");
	printf(ANSI_RESET);
	printf("m");
}

void apply_effect(struct player* person, int* card, int* lifes_on_field) {
/*Manage all the the effects (7,J,Q,K,1,neutral)*/
	int number;
	number = *card % 10;

	switch (number) {
		case 0: /* A */
			if (person->lifes <= 0) {
				return;
			}
			printf("%s, vite:   (%d -> %d)\n", person->name, person->lifes, (person->lifes - 1));
			person->lifes--;
			
			printf("vite in \"campo\":   (%d -> %d)\n", *lifes_on_field, (*lifes_on_field + 1));
			*lifes_on_field += 1;

			break;
		case 6: /* 7 */
			if (person->next->already_played == 1) {
				if (person->next->covered_revealed == 0) {
					person->next->covered_revealed = 1;
					return apply_effect(person->next, &person->next->covered, lifes_on_field);
				}
			} else {
				person->next->must_be_revealed = true;
			}
			break;
		case 7: /* J */
			if (person->lifes <= 0){
				return;
			}
			printf("%s, vite:   (%d -> %d)\n", person->name, person->lifes, (person->lifes - 1));
			person->lifes--;
			
			printf("%s, vite:   (%d -> %d)\n", person->prev->name, person->prev->lifes, (person->prev->lifes + 1));
			person->prev->lifes++;
			break;
		case 8: /* Q */
			if (person->lifes <= 0){
				return;
			}
			printf("%s, vite:   (%d -> %d)\n", person->name, person->lifes, (person->lifes - 1));
			person->lifes--;
			
			printf("%s, vite:   (%d -> %d)\n", person->next->next->name, person->next->next->lifes, (person->next->next->lifes + 1));
			person->next->next->lifes += 1;
			break;
		case 9: /* K */
			printf("vite in \"campo\":   (%d -> 0)\n", *lifes_on_field);
			printf("%s, vite:   (%d -> %d)\n", person->name, person->lifes, (person->lifes + *lifes_on_field));
			
			person->lifes += *lifes_on_field;
			*lifes_on_field = 0;
			break;
	
	default: /* 2 - 6 */
		printf("Non succede niente!\n");
		break;
	}
}


void print_info_card(int* card) {

	int number;
	number = *card % 10;

	switch (number) {
		case 0: /* A */
			printf("La carta A:\n");
			printf("Il giocatore lascia 1 punto vita sul \"campo\"!\n");
			break;
		case 6: /* 7 */
			printf("La carta 7:\n");
			printf("Il giocatore successivo scoprira' la sua carta coperta!\n");
			break;
		case 7: /* J */
			printf("La carta J:\n");
			printf("Il giocatore deve dare 1 punto vita al giocatore precedente!\n");
			break;
		case 8: /* Q */
			printf("La carta Q:\n");
			printf("Il giocatore deve dare 1 punto vita al secondo giocatore successivo!\n");
			break;
		case 9: /* K */
			printf("La carta K:\n");
			printf("Il giocatore prende tutti i punti sul \"campo\"!\n");
			break;
	default: /* 2 - 6 */
		printf("La carta %d, non ha nessun effetto\n", number + 1);
		break;
	}
}


void give_cards(struct player* head, int* deck) {

	struct player* currentNode = head;

	int counter = 0;

	do  {

		currentNode->uncovered = deck[counter++];
		currentNode->covered = deck[counter++];

		currentNode = currentNode->next;
	} while (currentNode != head);

}
