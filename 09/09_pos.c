#include "09.h"

static pos_t pos_move(pos_t pos, dir_t new_dir) {
	if(new_dir == DIR_UP)
		return (pos_t){pos.y - 1, .x = pos.x, .dir = DIR_UP};
	else if(new_dir == DIR_DOWN)
		return (pos_t){pos.y + 1, .x = pos.x, .dir = DIR_DOWN};
	else if(new_dir == DIR_LEFT)
		return (pos_t){pos.y, .x = pos.x - 1, .dir = DIR_LEFT};
	else if(new_dir == DIR_RIGHT)
		return (pos_t){pos.y, .x = pos.x + 1, .dir = DIR_RIGHT};
	else
		return pos_none();
}

//Given a tile and an entering direction, get the exit tile position and direction.
//Returns pos_none() when tile isn't a working track or when direction and tile are inconsistent:
//e.g. it makes no sense to enter a '|' tile from the left or right.
pos_t pos_cross(pos_t pos, char tile) {
	if       (tile == '|' && pos.dir == DIR_UP)    {
		return pos_move(pos, DIR_UP);
	} else if(tile == '|' && pos.dir == DIR_DOWN)  {
		return pos_move(pos, DIR_DOWN);
	} else if(tile == 'F' && pos.dir == DIR_UP)    {
		return pos_move(pos, DIR_RIGHT);
	} else if(tile == 'F' && pos.dir == DIR_LEFT)  {
		return pos_move(pos, DIR_DOWN);
	} else if(tile == '7' && pos.dir == DIR_UP)    {
		return pos_move(pos, DIR_LEFT);
	} else if(tile == '7' && pos.dir == DIR_RIGHT) {
		return pos_move(pos, DIR_DOWN);
	} else if(tile == 'L' && pos.dir == DIR_DOWN)  {
		return pos_move(pos, DIR_RIGHT);
	} else if(tile == 'L' && pos.dir == DIR_LEFT)  {
		return pos_move(pos, DIR_UP);
	} else if(tile == 'J' && pos.dir == DIR_DOWN)  {
		return pos_move(pos, DIR_LEFT);
	} else if(tile == 'J' && pos.dir == DIR_RIGHT) {
		return pos_move(pos, DIR_UP);
	} else if(tile == '-' && pos.dir == DIR_LEFT)  {
		return pos_move(pos, DIR_LEFT);
	} else if(tile == '-' && pos.dir == DIR_RIGHT) {
		return pos_move(pos, DIR_RIGHT);
	} else {
		return pos_none();
	}
}

inline pos_t pos_none(void) {
	return (pos_t){0, 0, DIR_NONE};
}

inline pos_stack_t pos_stack_empty(void) {
	return (pos_stack_t){NULL, 0, 0};
}

pos_t pos_stack_pop(pos_stack_t *stack) {
	//Safety null check, shouldn't happen
	if(stack == NULL)
		return pos_none();

	//Stack is empty
	if(stack->len == 0)
		return pos_none();

	//Reduce stack length and take last element of the stack
	stack->len -= 1;
	return stack->arr[stack->len];
}

void pos_stack_push(pos_stack_t *stack, pos_t pos) {
	//Safety null check, shouldn't happen
	if(stack == NULL)
		return;

	//Don't add pos_none to the stack, pop should only return pos_none if stack is empty
	if(pos.dir == DIR_NONE)
		return;

	//If stack buffer is full, increase its size
	if(stack->len == stack->capacity) {
		stack->capacity += 16;
		stack->arr = realloc(stack->arr, stack->capacity * sizeof(pos_t));
	}

	//Append as last element of the stack and increase its length
	stack->arr[stack->len] = pos;
	stack->len += 1;
}

//Get the next valid tile type to place for a given direction, made to iterate over i.
//Returns 0 if direction is DIR_NONE or i >= 3 (there are only three valid tile types per direction).
//Up:    | then F then 7
//Down:  | then J then L
//Left:  - then F then L
//Right: - then J then 7
char pos_valid_tiles(pos_t pos, uint_t i) {
	if       (i == 0 && (pos.dir == DIR_UP || pos.dir == DIR_DOWN)) {
		return '|';
	} else if(i == 0 && (pos.dir == DIR_LEFT || pos.dir == DIR_RIGHT)) {
		return '-';
	} else if(i == 1 && (pos.dir == DIR_UP || pos.dir == DIR_LEFT)) {
		return 'F';
	} else if(i == 1 && (pos.dir == DIR_DOWN || pos.dir == DIR_RIGHT)) {
		return 'J';
	} else if(i == 2 && (pos.dir == DIR_UP || pos.dir == DIR_RIGHT)) {
		return '7';
	} else if(i == 2 && (pos.dir == DIR_DOWN || pos.dir == DIR_LEFT)) {
		return 'L';
	} else {
		return 0;
	}
}
