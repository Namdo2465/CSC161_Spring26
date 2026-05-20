#include <ncurses.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

// You can adjust the frame rate to change the game speed. The demo runs at 4 frames per second.
#define FRAME_RATE 4
#define BOARD_WIDTH 35
#define BOARD_HEIGHT 25

#define CELL_EMPTY 0
#define CELL_BLUE 1
#define CELL_YELLOW 2

typedef enum {
  UP,
  DOWN,
  LEFT,
  RIGHT
} Direction;

typedef struct {
  int x;
  int y;
  Direction dir;
} Player;

/**
 * Sleep for a given number of milliseconds
 * \param   ms  The number of milliseconds to sleep for
 */
void sleep_ms(size_t ms) {
  struct timespec ts;
  size_t rem = ms % 1000;
  ts.tv_sec = (ms - rem) / 1000;
  ts.tv_nsec = rem * 1000000;

  // Sleep repeatedly as long as nanosleep is interrupted
  while (nanosleep(&ts, &ts) != 0) {}
}

// initialize a board and filled it with empty cells
void initialize_board(int board[BOARD_HEIGHT][BOARD_WIDTH]) {
  for (int y = 0; y < BOARD_HEIGHT; y++) {
    for (int x = 0; x < BOARD_WIDTH; x++) {
      board[y][x] = CELL_EMPTY;
    }
  }
}

// Initialize the players with their starting positions, directions, and trail colors
void initialize_players(Player *blue, Player *yellow, int board[BOARD_HEIGHT][BOARD_WIDTH]) {
  blue->x = BOARD_WIDTH / 2;
  blue->y = BOARD_HEIGHT-1;
  blue->dir = UP;

  yellow->x = BOARD_WIDTH/2;
  yellow->y = 0;
  yellow->dir = DOWN;

  board[blue->y][blue->x] = CELL_BLUE;
  board[yellow->y][yellow->x] = CELL_YELLOW;
}

// Draw a single cell at the given screen coordinates with the specified color pair
void draw_cell(int screen_row, int screen_col, int color_pair) {
  attron(COLOR_PAIR(color_pair));
  mvprintw(screen_row, screen_col, "  ");
  attroff(COLOR_PAIR(color_pair));
}

// Draw the entire game board, including the borders and the cells based on their state (empty, blue, or yellow)
void draw_game(int board[BOARD_HEIGHT][BOARD_WIDTH],int crash_x, int crash_y) {
  clear();
  // Draw the top and bottom borders 
  for (int x = 0; x < BOARD_WIDTH + 2; x++) {
    draw_cell(0, x * 2, 4);
    draw_cell(BOARD_HEIGHT + 1, x * 2, 4);
  }
  // Draw the left and right borders, and the cells in between
  for (int y = 0; y < BOARD_HEIGHT; y++) {
    draw_cell(y + 1, 0, 4);
    draw_cell(y + 1, (BOARD_WIDTH + 1) * 2, 4);
    // For each cell in the row, determine what to draw based on its state
    for (int x = 0; x < BOARD_WIDTH; x++) {
      if (x == crash_x && y == crash_y) {
        // Draw the crash location in red
        draw_cell(y + 1, (x + 1) * 2, 3);
      } else if (board[y][x] == CELL_BLUE) {
        // Draw blue player trail
        draw_cell(y + 1, (x + 1) * 2, 1);
      } else if (board[y][x] == CELL_YELLOW) {
        // Draw yellow player trail
        draw_cell(y + 1, (x + 1) * 2, 2);
      } else {
        // Draw empty cell
        draw_cell(y + 1, (x + 1) * 2, 0);
      }
    }
  }
}

// Calculate the next position of a player based on their current direction. The next position is returned through the next_x and next_y pointers.
void next_position(const Player *player, int *next_x, int *next_y) {
  *next_x = player->x;
  *next_y = player->y;
  // Update the next position based on the player's current directin 
  if (player->dir == UP) {
    *next_y -= 1;
  } else if (player->dir == DOWN) {
    *next_y += 1;
  } else if (player->dir == LEFT) {
    *next_x -= 1;
  } else if (player->dir == RIGHT) {
    *next_x += 1;
  }
}

// Check if the next direction is opposite to the current direction.
bool is_opposite(Direction current, Direction next) {
  if (current == UP && next == DOWN) {
    return true;
  }
  if (current == DOWN && next == UP) {
    return true;
  }
  if (current == LEFT && next == RIGHT) {
    return true;
  }
  if (current == RIGHT && next == LEFT) {
    return true;
  }
  return false;
}

// Change the player's direction if the next direction is not opposite to the current direction. 
void change_direction(Player *player, Direction next_dir) {
  if (!is_opposite(player->dir, next_dir)) {
    player->dir = next_dir;
  }
}

// Handle the player's input and change their direction accordingly: Arrow keys for blue and WASD for yellow
void handle_players_input(Player *blue, Player *yellow) {
  int ch = getch();
  // Loop through all available input characters and update the plaers' directions based on the keys pressed
  while (ch != ERR) {
    // Handle blue player arrow key inputs
    if (ch == KEY_UP) {
      change_direction(blue, UP);
    } else if (ch == KEY_DOWN) {
      change_direction(blue, DOWN);
    } else if (ch == KEY_LEFT) {
      change_direction(blue, LEFT);
    } else if (ch == KEY_RIGHT) {
      change_direction(blue, RIGHT);
      // Handle yellow player WASD key inputs
    } else if (ch == 'w' || ch == 'W') {
      change_direction(yellow, UP);
    } else if (ch == 's' || ch == 'S') {
      change_direction(yellow, DOWN);
    } else if (ch == 'a' || ch == 'A') {
      change_direction(yellow, LEFT);
    } else if (ch == 'd' || ch == 'D') {
      change_direction(yellow, RIGHT);
    }

    ch = getch();
  }
}

// Check if the next position collides with the border of the board
bool collide_w_border(int x, int y) {
 if(x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT) {
   return true;
 }
  return false;
}

// Check if the next position collides with the trail of either player
bool hits_trail(int board[BOARD_HEIGHT][BOARD_WIDTH], int x, int y) {
  return board[y][x] != CELL_EMPTY;
}

// Show result message and wait for the player to press space to exit the game.
void show_result(const char *message, int board[BOARD_HEIGHT][BOARD_WIDTH], int crash_x, int crash_y) {
  draw_game(board, crash_x, crash_y);

  int board_screen_height = BOARD_HEIGHT + 2;
  int board_screen_width = (BOARD_WIDTH + 2) * 2;

  int box_height = 5;
  int box_width = 28;

  int box_row = (board_screen_height - box_height) / 2;
  int box_col = (board_screen_width - box_width) / 2;

  attron(COLOR_PAIR(5));
  // Draw a white box in the center of the screen to display the result message
  for (int r = 0; r < box_height; r++) {
    for (int c = 0; c < box_width; c++) {
      mvaddch(box_row + r, box_col + c, ' ');
    }
  }
  // Display the result message and instructions to exit the game inside the box
  mvprintw(box_row + 1, box_col + 8, "%s", message);
  mvprintw(box_row + 3, box_col + 4, "Press space to exit.");
  attroff(COLOR_PAIR(5));

  refresh();

  int ch = getch();
  while (ch != ' ') {
    ch = getch();
  }
}

int main() {
  int board[BOARD_HEIGHT][BOARD_WIDTH];
  Player blue;
  Player yellow;

  // Set up ncurses
  initscr();              // Initialize the standard window
  noecho();               // Don't display keys when they are typed
  nodelay(stdscr, true);  // Set up non-blocking input with getch()
  keypad(stdscr, true);   // Allow arrow keys
  curs_set(false);        // Hide the cursor

  // TODO: Implement the lightcycle game using a game loop
  // Tell ncurses to initialize color support
  start_color();

  // Color pair 0 is white text on a black background
  init_pair(0, COLOR_WHITE, COLOR_BLACK);
  // Color pair 1 is white text on a blue background
  init_pair(1, COLOR_WHITE, COLOR_BLUE);
  // Color pair 2 is white text on a yellow background
  init_pair(2, COLOR_WHITE, COLOR_YELLOW);
  // Color pair 3 for crashing players
  init_pair(3, COLOR_WHITE, COLOR_RED);
  // Color pair 4 for border
  init_pair(4, COLOR_WHITE, COLOR_WHITE);
  // Color pair 5 for result letters
  init_pair(5, COLOR_BLACK, COLOR_WHITE);  
  // Initialize the game board and players
  initialize_board(board);
  initialize_players(&blue, &yellow, board);

  int crash_x = -1;
  int crash_y = -1; 

  bool game_over = false;
  bool blue_crashed = false;
  bool yellow_crashed = false;
  // Main game loop: continue until a player crashes
  while(!game_over) {
    int blue_next_x;
    int blue_next_y;
    int yellow_next_x;
    int yellow_next_y;

    // Get player input and calculate next positions
    handle_players_input(&blue, &yellow);
    next_position(&blue, &blue_next_x, &blue_next_y);
    next_position(&yellow, &yellow_next_x, &yellow_next_y);
    // Check for collisions with borders, trails
    if (collide_w_border(blue_next_x, blue_next_y) || hits_trail(board, blue_next_x, blue_next_y)) {
      blue_crashed = true;
    }
    if (collide_w_border(yellow_next_x, yellow_next_y) || hits_trail(board, yellow_next_x, yellow_next_y)) {
      yellow_crashed = true;
    }
    // Check if both players crash at the same time
    if (!blue_crashed && !yellow_crashed &&
        blue_next_x == yellow_next_x && blue_next_y == yellow_next_y) {
      blue_crashed = true;
      yellow_crashed = true;
      crash_x = blue_next_x;
      crash_y = blue_next_y;
    }
    // End the game if either player crashes
    if (blue_crashed || yellow_crashed) {
      game_over = true;
    } else{
      // Update the players' positions on the board and draw the game state
      blue.x = blue_next_x;
      blue.y = blue_next_y;
      yellow.x = yellow_next_x;
      yellow.y = yellow_next_y;

      board[blue.y][blue.x] = CELL_BLUE;
      board[yellow.y][yellow.x] = CELL_YELLOW;
    }
    // Render the game state to the screen and wait for the next frame
    draw_game(board, crash_x, crash_y);
    refresh();

    sleep_ms(3000/FRAME_RATE);
  }
  // Display the result of the game based on which player(s) crashed
  if (blue_crashed && yellow_crashed) {
    show_result("Tie game!", board, crash_x, crash_y);
  } else if (blue_crashed) {
    show_result("Yellow wins!", board, crash_x, crash_y);
  } else {
    show_result("Blue wins!", board, crash_x, crash_y);
  }
  // Clean up ncurses and exit the program
  endwin();
  return 0;
}

