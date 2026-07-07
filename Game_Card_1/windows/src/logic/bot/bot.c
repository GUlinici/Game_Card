/**
 * @file bot.c
 * @brief Simple rule-based AI for deciding whether to play the covered card.
 */

#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <stdbool.h>

#include "./bot.h"
#include "./../player/players.h"

//Iternal helpers:
#define gioca true
#define Non_gioca false

bool botThink (int* card, int* difficulty, int* botHp, int* lifes_on_field) {
    int number;
	number = *card % 10;


    switch (*difficulty) {
        case EASY_DIFFICULTY:
            if(number == 0 || number == 7 || number == 8 ){ // Randomly plays cards that usually cost life points
                return (rand() % 100) < 70 ? gioca : Non_gioca;
            } else if (number ==6) {
                return Non_gioca;  //Never reveals the next player's hiddennumber
            }else if(number >= 1 && number <= 5){ 
                return rand() % 2 == 0? Non_gioca : gioca; // Randomly decides whether to play neutral cards
            } else if(number == 9 && *lifes_on_field >= 2){
                return gioca; // Plays the K if there are at least 2 lifes_on_field
            } else {
                return Non_gioca;
            }
        case NORMAL_DIFFICULTY:
        if(*botHp <= 1 && (number == 0 || number == 7 || number == 8)){
            return Non_gioca;  
        } else if (number == 9 || number == 6){
            return gioca; 
        } else if (number >= 1 && number <= 5){ 
              return rand() % 2 == 0? Non_gioca : gioca; //Randomly decides whether to play neutral cards
        } else {
            return gioca;
        }
        
        case HARD_DIFFICULTY:
        if(number == 0 || number == 7 || number == 8){ 
            return Non_gioca; //Never plays dangerous cards that cost lives
        } else if(number == 9 || number == 6) {
            return gioca; // Always plays the
        } else if(number >= 2 && number <= 6){
            return gioca; //Always plays neutral cards
        } else{
            return gioca;
        }
           
    default:
        return Non_gioca;
        
    }

}
