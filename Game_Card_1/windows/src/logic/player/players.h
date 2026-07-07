/**
 * @file players.h
 * @brief Public interface for player‑list management and I/O helpers.
 */

#ifndef _PLAYERS_H_
#define _PLAYERS_H_ 1

#include <stdbool.h>

/** Maximum number of total participants allowed by the game rules. */
#define MAX_PLAYERS 20

/** Identifiers used in the @c type field of ::player. */
#define PLAYER 0
#define BOT    1

/**
 * @struct player
 * @brief Doubly linked circular‑list node representing either a human player or a bot.
 */
struct player {
    char  name[16];           /**< Display name (null‑terminated).                 */
    int   lifes;              /**< Current life points of the participant.         */
    int   type;               /**< ::PLAYER or ::BOT.                              */
    int   difficulty;         /**< Bot AI difficulty (ignored when @c type==PLAYER).*/
    bool  covered_revealed;   /**< @c true if the covered card has been revealed.  */
    bool  must_be_revealed;   /**< Forced‑reveal flag coming from card *7* effect. */
    bool  already_played;     /**< Prevents multiple activations within one round. */
    int   covered;            /**< Encoded *covered* card.                         */
    int   uncovered;          /**< Encoded *face‑up* card.                         */
    struct player *next;      /**< Next player clockwise in the ring.              */
    struct player *prev;      /**< Previous player counter‑clockwise.              */
};

/** Head of the circular list – initialised by @c main(). */
extern struct player* listPlayers;

/* ------------------------------------------------------------------------- */
/**
 * @brief Sanity‑checks numeric CLI input in the inclusive range 0‑20.
 *
 * @param input      Null‑terminated string read from @c stdin.
 * @param converted  Output parameter receiving the parsed integer.
 * @retval true  Input is numeric and within range.
 * @retval false Otherwise – the function prints an explanatory message.
 */
extern bool check_input(char*, int*);
extern void add_players(int*, int*);
extern void add_bots(int*, int*);
extern void print_player(struct player*);
extern void remove_players(struct player*);


#endif /* _PLAYERS_H_ */
