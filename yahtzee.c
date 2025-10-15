#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

int roll_dice(void) {
  int roll_value = rand() % 6;
  roll_value++;
  return roll_value;
}

// function to check if the user wants to reroll their dice
bool is_reroll(void) {
  int reroll_choice = 0;

  // collecting and validating user input
  do {
    printf("\nWould you like to reroll?\n  1. Yes\n  2. No\nEnter the number of your choice: ");
    scanf("%d", &reroll_choice); 

    if (reroll_choice == 1 | reroll_choice == 2) {
      break;
    } else {
      printf("Invalid choice, try again.\n");
    }
  } while (getchar() == '\n'); // clears user input

  // returns the result of the user's input (to use in main())
  if (reroll_choice == 1) {
    return true;
  } else {
    return false;
  }
}

void reroll_dice(int* dice1, int* dice2, int* dice3, int* dice4, int* dice5) {
  int dice_select;
  int select_again;
  int old_dice1 = *dice1;
  int old_dice2 = *dice2;
  int old_dice3 = *dice3;
  int old_dice4 = *dice4;
  int old_dice5 = *dice5;

  // this loop allows the user to select multiple dice to roll
  do {
    // this loop validates the user's seleted dice input
    do {
      // outputs the user's current dice (the dice they rolled before chosing to reroll their dice)
      printf("\nYour rolls are: %d, %d, %d, %d, %d\n", old_dice1, old_dice2, old_dice3, old_dice4, old_dice5);
      printf("Select the dice you wish to reroll from dice 1, 2, 3, 4 or 5: ");
      scanf("%d", &dice_select);

      if (dice_select > 0 && dice_select < 6) {
          break;
        } else {
          printf("Invalid selection, try again.\n");
        }
    } while (getchar() == '\n');

    // changes the value of the pointer of the user's dice to a new random roll
    if (dice_select == 1) {
        *dice1 = roll_dice();
      } else if (dice_select == 2) {
        *dice2 = roll_dice();
      } else if (dice_select == 3) {
        *dice3 = roll_dice();
      } else if (dice_select == 4) {
        *dice4 = roll_dice();
      } else if (dice_select == 5) {
        *dice5 = roll_dice();
      }

    // prompts the user to select if they would like to select a new dice to reroll and validates the user input
    do {
      printf("\nWould you like to select another dice to reroll?\n   1. Yes\n   2. No\nEnter the number of your selection: ");
      scanf("%d", &select_again);

      if ((select_again == 1) | (select_again == 2)) {
        break;
      }
      printf("Invalid input, try again.");
    } while (getchar() != '\n');
    
    if (select_again == 2) {
      break;
    }
  } while (getchar() == '\n');
}

// calculates the user's score based on the scoreline they chose
int calculate_score(int num, int* dice1, int* dice2, int* dice3, int* dice4, int* dice5) {
  int num_count = 0;

  if (num == *dice1) {
    num_count++;
  }

  if (num == *dice2) {
    num_count++;
  }

  if (num == *dice3) {
    num_count++;
  }

  if (num == *dice4) {
    num_count++;
  }

  if (num == *dice5) {
    num_count++;
  }

  return num * num_count;
}

void set_score(int *score, int* dice1, int* dice2, int* dice3, int* dice4, int* dice5) {
  // prints the scoreboard befor the player changes it
  printf("\n------ Scoreboard ------\n");

  for (int i = 0; i <= 5; i++) {
    if (score[i] == -1) {
      printf("%d. X\n", (i + 1));
    } else {
      printf("%d. %d\n", (i + 1), score[i]);
    }
  }

  int scoreline;

  // collects and validates the user input. then calls calculate_score() to calculate and
  // set the correct index in score to the turn's core (if the user's input is valid)
  do {
    printf("Enter the number of the line you would like to add your score to (1, 2, 3, 4, 5, 6): ");
    scanf("%d", &scoreline);

    if ((-1 != score[scoreline - 1]) | (scoreline < 1 | scoreline > 6)) {
      printf("Invalid input. Try again.");
    } else {
      score[scoreline - 1] = 0;
      score[scoreline - 1] = calculate_score(scoreline, dice1, dice2, dice3, dice4, dice5);
      break;
    } 
  } while (getchar() == '\n');

  // prints the scoreboard after the player changes it
  printf("\n------ Updated Scoreboard ------\n");

  for (int i = 0; i <= 5; i++) {
    if (score[i] == -1) {
      printf("%d. X\n", (i + 1));
    } else {
      printf("%d. %d\n", (i + 1), score[i]);
    }
  }
}

// function to check if the user wants to play again
bool is_play_again(void) {
  int play_again = 0;

  // validates the user's input
  do {
    printf("\nWould you like to play again?\n   1. Yes\n   2. No\nEnter the number of your selection: ");
    scanf("%d", &play_again);

    if ((play_again == 1) | (play_again == 2)) {
      break;
    } else {
      printf("Invalid selection, try again. \n");
    }
  } while (getchar() != '\n');

  if (play_again == 1) {
    return true;
  } else {
    return false;
  }
}

int main() {
  // sets the random seed to the current time (in seconds)
  srand(time(NULL));

  // game loop
  do {
    printf("\n------ Welcome to Yahtzee! ------\n");

    // array to store the user's score per scoreline (each scoreline is a n index in the array) 
    int score[6] = {-1, -1, -1, -1, -1, -1};
    // counts the number of empty scorelines
    int empty_scorelines = 6;

    // this code runs until all score lines are filled
    do {
      // to store the dice rolls
      int dice1 = roll_dice();
      int dice2 = roll_dice();
      int dice3 = roll_dice();
      int dice4 = roll_dice();
      int dice5 = roll_dice();
      int reroll_counter = 0;

      printf("\nYour dice are: %d, %d, %d, %d, %d\n", dice1, dice2, dice3, dice4, dice5);

      // asks the user to reroll is the number of their rerolls is less than 2 (the max no. of rerolls)
      while (reroll_counter < 2) {
        if (is_reroll()) {
          reroll_counter++;
          reroll_dice(&dice1, &dice2, &dice3, &dice4, &dice5);
          printf("\nYour dice are now: %d, %d, %d, %d, %d\n", dice1, dice2, dice3, dice4, dice5);
        } else {
          break;
        }
      }

      // sets the user's score according to teh value of their dice
      set_score(score, &dice1, &dice2, &dice3, &dice4, &dice5);
      empty_scorelines--;
    } while (empty_scorelines > 0);

    int total_score = 0;

    // prints the user's total score when all scorelines are filled
    for (int i = 0; i <= 5; i++) {
      total_score += score[i];
    }
    printf("\nYour final score is: %d\n", total_score);

    // calls is_play_again to check if the user wants to play the game again
    if (!(is_play_again())) {
      break;
    }
  } while (true);
}