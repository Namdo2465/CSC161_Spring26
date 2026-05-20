#include <ncurses.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

#include "map.h"
#include "movelist.h"
#include "util.h"

#define FRAME_RATE 30

// Set the player move speed in steps per second
#define MOVE_SPEED 10

#define UNVISITED -1

// Queue structure for BFS pathfinding
typedef struct {
  coord_t* data;
  int front;
  int back;
  int size;
  int capacity;
} coord_queue_t;

// Initialize a queue with a given capacity. The q parameter points to a space that holds a queue
void queue_init(coord_queue_t* q, int capacity) {
  q->data = malloc(sizeof(coord_t) * capacity);
  q->front = 0;
  q->back = 0;
  q->size = 0;
  q->capacity = capacity;
}

// Clean up allocated memory in a queue and reset its fields.
void queue_destroy(coord_queue_t* q) {
  free(q->data);
  q->data = NULL;
  q->front = 0;
  q->back = 0;
  q->size = 0;
  q->capacity = 0;
}

// Check if the queue is empty
bool queue_is_empty(coord_queue_t* q) {
  return q->size == 0;
}

// Add a coordinate to the back of the queue
void enqueue(coord_queue_t* q, coord_t c) {
  // Don't add if the queue is full
  if (q->size >= q->capacity || q->capacity == 0) {
    return;
  }
  q->data[q->back] = c;
  // Move the back index forward
  q->back = (q->back + 1);
  q->size++;
}

// Remove and return a coordinate from the front of the queue. Returns {0, 0} if the queue is empty
coord_t dequeue(coord_queue_t* q) {
  coord_t result = {0, 0};
  // Don't remove if the queue is empty
  if (q->size == 0 || q->capacity == 0) {
    return result;
  }
  result = q->data[q->front];
  // Move the front index forward
  q->front = (q->front + 1);
  q->size--;

  return result;
}

// Move a coordinate in a given direction and return the new coordinate
coord_t move_coord(coord_t c, dir_t d) {
  if (d == DIR_N) {
    c.y--;
  } else if (d == DIR_E) {
    c.x++;
  } else if (d == DIR_S) {
    c.y++;
  } else if (d == DIR_W) {
    c.x--;
  }

  return c;
}

// Return the opposite direction of d. Returns EMPTY if d is not a valid direction
dir_t opposite_dir(dir_t d) {
  if (d == DIR_N) {
    return DIR_S;
  } else if (d == DIR_E) {
    return DIR_W;
  } else if (d == DIR_S) {
    return DIR_N;
  } else if (d == DIR_W) {
    return DIR_E;
  }

  return EMPTY;
}

// Check if a coordinate is within the bounds of the map
bool in_bounds(map_t map, coord_t c) {
  return c.x >= 0 && c.x < map.width && c.y >= 0 && c.y < map.height;
}

// Find a path from the player position to dest and add the necessary moves to the movelist
void plan_route(map_t map, coord_t player, coord_t dest, movelist_t* moves) {
  movelist_clear(moves);
  // Check if the player and destination coordinates are in bounds
  if (!in_bounds(map, player) || !in_bounds(map, dest)) {
    return;
  }
  // Check if the destination is a valid place to move
  if (!can_move(map, dest)) {
    return;
  }
  // Check if the player is already at the destination
  if (player.x == dest.x && player.y == dest.y) {
    return;
  }
  // Create a 2D array to store distances from the player position.
  int dist[map.height][map.width];
  // Initialize all distances to UNVISITED
  for (int y = 0; y < map.height; y++) {
    for (int x = 0; x < map.width; x++) {
      dist[y][x] = UNVISITED;
    }
  }

  coord_queue_t q;
  // Initialize a queue with enough capacity to hold all coordinates on the map (worst case scenario for BFS)
  queue_init(&q, map.width * map.height);

  // Set the distance to the player's starting position to 0 and enqueue it
  dist[player.y][player.x] = 0;
  enqueue(&q, player);

  dir_t directions[4] = {DIR_N, DIR_E, DIR_S, DIR_W};
  // Carry out BFS to find the shortest path from player to dest
  while (!queue_is_empty(&q)) {
    coord_t current = dequeue(&q);

    if (current.x == dest.x && current.y == dest.y) {
      break;
    }
    // Check all four directions from the current coordinate
    for (int i = 0; i < 4; i++) {
      coord_t next = move_coord(current, directions[i]);
      // Skip invalid neighbouring cells
      if (!in_bounds(map, next)) {
        continue;
      }
      if (!can_move(map, next)) {
        continue;
      }
      if (dist[next.y][next.x] != UNVISITED) {
        continue;
      }
      // Update the distance to the neighbouring cell as one more than current cell and enqueue it
      dist[next.y][next.x] = dist[current.y][current.x] + 1;
      enqueue(&q, next);
    }
  }
  // If the destination was never reached, return without adding any moves
  if (dist[dest.y][dest.x] == UNVISITED) {
    queue_destroy(&q);
    return;
  }

  coord_t current = dest;
  // Backtrack from the destination to the player to find the shortest path 
  while (!(current.x == player.x && current.y == player.y)) {
    int current_dist = dist[current.y][current.x];
    bool found_prev = false;
    // Check all four directions from the current coordinate to find the previous coordinate in the path
    for (int i = 0; i < 4; i++) {
      coord_t prev = move_coord(current, directions[i]);

      if (!in_bounds(map, prev)) {
        continue;
      }
      // If the distance to the previous coordinate is one less than the distance to the current coordinate, 
      //it means it's part of the path from player to dest. 
      //Add the opposite direction to the movelist and update current to be the previous coordinate.
      if (dist[prev.y][prev.x] == current_dist - 1) {
        movelist_add_front(moves, opposite_dir(directions[i]));
        current = prev;
        found_prev = true;
        break;
      }
    }
    // If we couldn't find a previous coordinate, clear the movelist and return.
    if (!found_prev) {
      movelist_clear(moves);
      queue_destroy(&q);
      return;
    }
  }

  queue_destroy(&q);
}

int main(int argc, char** argv) {
  // Check for an argument
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <map file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Load a map
  map_t map;
  if (!load_map(argv[1], &map)) {
    fprintf(stderr, "Failed to load map %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  // Set up ncurses
  initscr();              // Initialize the standard window
  noecho();               // Don't display keys when they are typed
  nodelay(stdscr, true);  // Set up non-blocking input with getch()
  keypad(stdscr, true);   // Allow arrow keys
  curs_set(false);        // Hide the cursor

  // Accept mouse clicks
  mousemask(BUTTON1_CLICKED, NULL);

  // Set up colors for each cell type in the mapp
  start_color();
  init_pair(CELL_BLANK, COLOR_WHITE, COLOR_BLACK);
  init_pair(CELL_GRASS, COLOR_BLACK, COLOR_GREEN);
  init_pair(CELL_WALL, COLOR_BLACK, COLOR_WHITE);
  init_pair(CELL_LAKE, COLOR_BLACK, COLOR_BLUE);

  // Keep track of the player position
  coord_t player = map.start;

  // Keep track of where the current view is
  coord_t viewport = {0, 0};

  // Keep a list of moves
  movelist_t moves;
  movelist_init(&moves);

  // Keep track of how many frames the player must wait before moving again
  size_t frames_until_move = 0;

  // Start the game loop
  bool running = true;
  while (running) {
    // Check for user input
    int input;
    while ((input = getch()) != ERR) {
      if (input == 'q') {
        // Exit when the user types q
        running = false;
      
      } else if (input == KEY_UP) {
        // Clear the move queue and add one move north
        movelist_clear(&moves);
        movelist_add_front(&moves, DIR_N);
      
      } else if (input == KEY_DOWN) {
        // Clear the move queue and add one move south
        movelist_clear(&moves);
        movelist_add_front(&moves, DIR_S);
      
      } else if (input == KEY_LEFT) {
        // Clear the move queue and add one move west
        movelist_clear(&moves);
        movelist_add_front(&moves, DIR_W);

      } else if (input == KEY_RIGHT) {
        // Clear the move queue and add one move east
        movelist_clear(&moves);
        movelist_add_front(&moves, DIR_E);

      } else if (input == KEY_MOUSE) {
        // A mouse click was detected. Get the coordinates
        MEVENT m_event;
        if (getmouse(&m_event) == OK) {
          // Clear the movelist
          movelist_clear(&moves);

          // Calculate the destination the player should move to
          coord_t dest;
          dest.x = m_event.x / 2 + viewport.x;
          dest.y = m_event.y + viewport.y;

          // Plan a route to the destination
          plan_route(map, player, dest, &moves);
        }
      }
    }

    // Is it time to move?
    if (frames_until_move == 0) {
      // Yes. Grab a move if we have one
      dir_t move = movelist_take_front(&moves);
      if (move != EMPTY) {
        // Calculate the next player position
        coord_t next = player;
        if (move == DIR_N) {
          next.y--;
        } else if (move == DIR_E) {
          next.x++;
        } else if (move == DIR_S) {
          next.y++;
        } else if (move == DIR_W) {
          next.x--;
        }

        // Can the player move to the new position?
        if (can_move(map, next)) {
          // Yes. Update the player position.
          player = next;

          // Set a delay before the next move
          frames_until_move = FRAME_RATE / MOVE_SPEED;
        
        } else {
          // Clear the whole movelist when there's a collision
          movelist_clear(&moves);
        }
      }

    } else {
      // No. Decrement the frame count
      frames_until_move--;
    }

    // Display the map and player
    display_map(map, player, &viewport);

    // Display everything
    refresh();

    // Pause to limit frame rate
    sleep_ms(1000 / FRAME_RATE);
  }

  // Shut down
  endwin();

  // Clean up the movelist
  movelist_destroy(&moves);

  // Clean up the map
  free_map(&map);
}
