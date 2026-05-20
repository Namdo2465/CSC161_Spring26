#include "movelist.h"

#include <stdlib.h>
#include <string.h>

// Create a new node
move_node_t* make_node(dir_t d) {
  move_node_t* node = malloc(sizeof(move_node_t));
  node->dir = d;
  node->next = NULL;
  node->prev = NULL;

  return node;
}

// Initialize a movelist. The m parameter points to space that holds a movelist
void movelist_init(movelist_t* m) {
  m->front = NULL;
  m->back = NULL;
}

// Clean up allocated memory in a movelist.
void movelist_destroy(movelist_t* m) {
  movelist_clear(m);
}

// Peek at the value at the front of movelist m. Returns EMPTY if the list is empty
dir_t movelist_peek_front(const movelist_t* m) {
  if (m == NULL || m->front == NULL) {
    return EMPTY;
  }

  return m->front->dir;
}

// Take the value at the front of movelist m. Returns EMPTY if the list is empty
dir_t movelist_take_front(movelist_t* m) {
  if (m == NULL || m->front == NULL) {
    return EMPTY;
  }

  move_node_t* initial_front = m->front;
  dir_t result = initial_front->dir;

  m->front = initial_front->next;
  if (m->front != NULL) {
    m->front->prev = NULL;
  } else {
    m->back = NULL;
  }

  free(initial_front);
  return result;
}

// Peek at the value at the back of movelist m. Returns EMPTY if the list is empty
dir_t movelist_peek_back(const movelist_t* m) {
  if (m == NULL || m->back == NULL) {
    return EMPTY;
  }

  return m->back->dir;
}


// Take the value at the back of movelist m. Returns EMPTY if the list is empty
dir_t movelist_take_back(movelist_t* m) {
  if (m == NULL || m->back == NULL) {
    return EMPTY;
  }

  move_node_t* initial_back = m->back;
  dir_t result = initial_back->dir;

  m->back = initial_back->prev;
  if (m->back != NULL) {
    m->back->next = NULL;
  } else {
    m->front = NULL;
  }

  free(initial_back);
  return result;
}

// Add a move to the front of movelist m
void movelist_add_front(movelist_t* m, dir_t d) {
  if (m == NULL) {
    return;
  }

  move_node_t* node = make_node(d);
  if (node == NULL) {
    return;
  }

  node->next = m->front;
  if (m->front != NULL) {
    m->front->prev = node;
  } else {
    m->back = node;
  }

  m->front = node;
}

// Add a move to the back of movelist m
void movelist_add_back(movelist_t* m, dir_t d) {
  if (m == NULL) {
    return;
  }

  move_node_t* node = make_node(d);
  if (node == NULL) {
    return;
  }

  node->prev = m->back;
  if (m->back != NULL) {
    m->back->next = node;
  } else {
    m->front = node;
  }

  m->back = node;
}

// Empty the movelist m
void movelist_clear(movelist_t* m) {
  if (m == NULL) {
    return;
  }

  while (m->front != NULL) {
    movelist_take_front(m);
  }
}
