/**
 * @file bot.h
 * @brief Bot decision engine.
 */

#ifndef _BOT_H_
#define _BOT_H_ 1

#include "./../card/cards.h"

#define EASY_DIFFICULTY   1 /**< bots help the players to win. */
#define NORMAL_DIFFICULTY 2 /**< bots try to win               */
#define HARD_DIFFICULTY   3 /**< bots try hard to win          */

/**
 * @brief Decides whether a bot should reveal/activate its covered card.
 *
 * @param card            Pointer to covered card value.
 * @param difficulty      Pointer to bot difficulty (EASY/NORMAL/HARD).
 * @param botHp           Pointer to bot current life total.
 * @param lifes_on_field  Pointer to shared life points on the table.
 *
 * @retval true  The bot will activate the card.
 * @retval false The bot keeps the card covered.
 */
extern bool botThink (int*, int*, int*, int*);

#endif /* _BOT_H_ */
