#include <stdio.h>
#include <string.h>

#define BOARD_WIDTH 7
#define BOARD_HEIGHT 6

// Constants to print in bold red text, bold yellow text, and to reset text style
#define START_RED "\033[1m\033[31m"
#define START_YELLOW "\033[1m\033[33m"
#define RESET_COLOR "\033[0m"

enum {
  ROW1 = 0,
  ROW2 = 7,
  ROW3 = 14,
  ROW4 = 21,
  ROW5 = 28,
  ROW6 = 35,
};

// Take in an array and print out the board 
void print_board (char * board) {
  printf(" A B C D E F G \n");
  //Iterate through the rows.
  for (int i = ROW1; i <= ROW6; i+=BOARD_WIDTH) {
    printf("|");
    //Iterate through the elements of the row, print in red for R, yellow for Y.
    for (int j=0; j<7; j++) {
      char move = board[i+j];
      if (move == 'R') {
        printf(START_RED"%c"RESET_COLOR, move);
        printf("|");
      } else if (move == 'Y') {
        printf(START_YELLOW"%c"RESET_COLOR, move);
        printf("|");
      } else {
        printf("%c|", move);
      }
    }
    printf("\n");
  }
  printf("---------------\n");
}

// Ask user to choose a column and return an index: 0 for A, 1 for B, 2 for C and so on. 
int take_move (void) {
  printf("Which column do you want to choose? Type in a capitalized letter A-G.\n");
  int user_input;
  //Asking for user input until its valid. 
  while (1) {
    user_input = getchar();

    //Checking user input
    if (getchar() != '\n') {
      printf("Type in only one letter.\n");
      //CLear any remaining input from the user
      while (getchar() != '\n') {continue;}

    } else if (user_input < 'A' || user_input > 'G') {
      printf("Type in a capilatized letter between A-G.\n");

    } else {
      break;
    }
  }
  return user_input - 65;
}

//Set the chosen space in the board to the current move (R or Y). Return 1 if column is not full, 0 if column is full. 
int play_move (int move, char player, char* board) {
  //Iterate through the rows, checking if that position in the row is taken. 
  for (int i = ROW6; i >= ROW1; i-=BOARD_WIDTH) {
    if (board[i+move] == ' ') {
      board[i+move] = player;
      return 1;
    }
  }
  return 0;
}

//Taking user input and play the move on the board.
void one_move (char player, char*board) {
  //Asking for a move until a column that is not full is chosen.
  while (1) {
    int move = take_move();
    int valid = play_move (move, player, board);
    if (valid) {
      break;
    } else {
      printf("Column is full,\n");
    }
  }
}

//Check win by row.
int check_win_row (char * board) {
  for (int i = ROW6; i >= ROW1; i-=BOARD_WIDTH) {
    for (int j=0; j<4; j++) {
      if (board[i+j] != ' ' && board[i+j] == board[i+j+1] && board[i+j] == board[i+j+2] && board[i+j] == board[i+j+3]) {
        return 1;
      }
    }
  }
  return 0;
}

//Check win by column.
int check_win_column (char* board) {
  for (int j=0; j<7; j++) {
    for (int i = ROW1; i <= ROW3; i+=BOARD_WIDTH) {
      if (board[j+i] != ' ' && board[j+i] == board[j+i+BOARD_WIDTH] && board[j+i] == board[j+i+2*BOARD_WIDTH] && board[j+i] == board[j+i+3*BOARD_WIDTH]){
        return 1;
      }
    }
  }
  return 0;
}

//Check for diagonal wins.
int check_win_diagonal (char* board) {
  int winning_combos[][4] = {{3, 9, 15, 21}, {4, 10, 16, 22}, {10, 16, 22, 28}, {5, 11, 17, 23}, {11, 17, 23, 29}, {17, 23, 29, 35}, {6, 12, 18, 24},\
  {12, 18, 24, 30}, {18, 24, 30, 36}, {13, 19, 25, 31}, {19, 25, 31, 37}, {20, 26, 32, 38}, {3, 11, 19, 27}, {2, 10, 18, 26}, {10, 18, 26, 34},\
  {1, 9, 17, 25}, {9, 17, 25, 33}, {17, 25, 33, 41}, {0, 8, 16, 24}, {8, 16, 24, 32}, {16, 24, 32, 40}, {7, 15, 23, 31}, {15, 23, 31, 39}, {14, 22, 30, 38}};

  //Iterate through the winning combinations and check if one combination satisfies. 
  for (int i=0; i<24; i++) {
    if (board[winning_combos[i][0]] != ' ' && board[winning_combos[i][0]] == board[winning_combos[i][1]] && board[winning_combos[i][0]] == board[winning_combos[i][2]] && board[winning_combos[i][0]] == board[winning_combos[i][3]]) {
      return 1;
    }
  }
  return 0;
}

//Check for wins in any directions.
int check_win (char* board) {
  return check_win_row (board) || check_win_column(board) || check_win_diagonal(board);
}

int main() {
  char board[42];

  //Setting the board to all blank spaces. 
  for(int i=0; i<42; i++) {
    board[i] = ' ';
  }

  print_board (board);
  
  //21 turns for each player. End the game when either player wins, or tie when all 42 turns are played.
  for (int i=0; i<21; i++) {
    printf("Yellow turn.\n");
    one_move('Y', board);
    print_board(board);
    //End the game if player yellow wins.
    if (check_win(board)) {
      printf("Yellow player wins!\n");
      return 0;
    }
    
    printf("Red turn.\n");
    one_move ('R', board);
    print_board(board);
    //End the game if player red wins.
    if (check_win(board)) {
      printf("Red player wins!\n");
      return 0;
    }
  }
  printf("It's a tie!");
}
