/**
 * @file cards.h
 * @brief Deck utilities, card I/O and in‑game effects.
 */

#ifndef _CARDS_H_
#define _CARDS_H_ 1

#include "./../player/players.h"

#define DECK_SIZE 40

extern struct card* deck;

extern void deck_shuffle(int*);
extern void print_card(int*);
extern void apply_effect(struct player*, int*, int*);
extern void print_info_card(int*);
extern void give_cards(struct player*, int*);


#endif  /* _CARD_H_ */
