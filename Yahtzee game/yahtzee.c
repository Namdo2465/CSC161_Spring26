#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// randomly roll a dice
int roll_dice(void) {
  return (rand() % 6) + 1; // returns a value between 1 and 6
}

// ask which number the user wants to keep
int ask_which_to_keep(void) {
  int choice;
  printf("Which number do you want to keep? (1-6, 0 to keep all the dices): ");
  scanf("%d", &choice);
  return choice;
}

// re-roll based on user choice
void re_roll(int* address1, int* address2, int* address3, int* address4, int* address5, int keep_num) {
  if (keep_num == 0){
    printf("You chose to keep all the dices.\nYou still have: %d %d %d %d %d\n", *address1, *address2, *address3, *address4, *address5);
  } else {
    if (*address1 != keep_num) *address1 = roll_dice();
    if (*address2 != keep_num) *address2 = roll_dice();
    if (*address3 != keep_num) *address3 = roll_dice();
    if (*address4 != keep_num) *address4 = roll_dice();
    if (*address5 != keep_num) *address5 = roll_dice();
    printf("After re-rolling, you have: %d %d %d %d %d\n", *address1, *address2, *address3, *address4, *address5);
  }
}

// ask for line on score_sheet
int ask_for_scoreline(void) {
  int line;
  printf("Which line do you want to score this roll on? (1-6): ");
  scanf("%d", &line);
  return line;
}

// check if the line is valid
bool is_valid_line(int line, int line_sheet[]) {
  for (int i = 0; i < 6; i++) {
    if (line == line_sheet[i]) {
      return false; // line already used
    } 
    }
  return true; // line is valid
}

// counter for each line score
int counter(int chosen_line, int num1, int num2, int num3, int num4, int num5) {
  int count = 0;
  if (chosen_line == num1) count++;
  if (chosen_line == num2) count++;
  if (chosen_line == num3) count++;
  if (chosen_line == num4) count++;
  if (chosen_line == num5) count++;
  return count*chosen_line;
}

// calculate score for a given line and print all scores:
void calculate_and_print_scores(int round_score, int chosen_line, int* address_line1, int* address_line2, int* address_line3, int* address_line4, int* address_line5, int* address_line6) {
  if (chosen_line == 1) {
    *address_line1 += round_score;
  } else if (chosen_line == 2) {
    *address_line2 += round_score;
  } else if (chosen_line == 3) {
    *address_line3 += round_score;
  } else if (chosen_line == 4) {
    *address_line4 += round_score;
  } else if (chosen_line == 5) {
    *address_line5 += round_score;
  } else if (chosen_line == 6) {
    *address_line6 += round_score;
  }
  printf("Scores:\n");
  printf("Line 1: %d\n", *address_line1);
  printf("Line 2: %d\n", *address_line2);
  printf("Line 3: %d\n", *address_line3);
  printf("Line 4: %d\n", *address_line4);
  printf("Line 5: %d\n", *address_line5);
  printf("Line 6: %d\n", *address_line6);
  int total_score = *address_line1 + *address_line2 + *address_line3 + *address_line4 + *address_line5 + *address_line6;
  printf("Current total Score: %d\n", total_score);
}


void one_round(int line_sheet[], int* address_line1, int* address_line2, int* address_line3, int* address_line4, int* address_line5, int* address_line6) {
  srand(time(NULL)); 
  int num1, num2, num3, num4, num5;
  num1 = roll_dice();
  num2 = roll_dice();
  num3 = roll_dice();
  num4 = roll_dice();
  num5 = roll_dice();
  printf("You rolled: %d %d %d %d %d\n", num1, num2, num3, num4, num5);
  int chosen_num = ask_which_to_keep();
  re_roll(&num1, &num2, &num3, &num4, &num5, chosen_num);
  int chosen_num2 = ask_which_to_keep();
  re_roll(&num1, &num2, &num3, &num4, &num5, chosen_num2);
  int chosen_line = ask_for_scoreline();
  while (is_valid_line(chosen_line, line_sheet) == false) {
    printf("This line is already chosen. Please choose another line.\n");
    chosen_line = ask_for_scoreline();
  } 
  line_sheet[chosen_line - 1] = chosen_line; // mark line as used
  printf("You scored this roll on line %d.\n", chosen_line);
  int round_score = counter(chosen_line, num1, num2, num3, num4, num5);
  calculate_and_print_scores(round_score, chosen_line, address_line1, address_line2, address_line3, address_line4, address_line5, address_line6);
}

int main() {
  int line_sheet[6] = {0, 0, 0, 0, 0, 0};
  int line1_score = 0; int line2_score = 0; int line3_score = 0; int line4_score = 0; int line5_score = 0; int line6_score = 0;
  for (int x=0; x<6; x++){
    if (x==0) printf("Welcome to Yahtzee!\n----- Round 1 -----\n");
    else printf("----- Round %d -----\n", x+1);
    one_round(line_sheet, &line1_score, &line2_score, &line3_score, &line4_score, &line5_score, &line6_score);
  } 
}
