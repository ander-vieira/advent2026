#include "09.h"

//Part 2 logic: traverse the track and fill in the damaged tracks recursively, checking for conflicts.
//When you place a tile, verify the board remains consistent by flood filling and ensuring every tile is accessible.
//When you get back to the starting tile, the loop is complete.
//A VERY brute-force approach that I had to make iterative instead of recursive because of stack limits,
//but it works so I'm leaving it here for posterity.
//If part 2 takes over 1 minute to be solved, that's expected with this approach.

inline static track_t track_none(void) {
	return (track_t){pos_none(), 0, 0};
}

inline static track_stack_t track_stack_empty(void) {
	return (track_stack_t){NULL, 0, 0};
}

inline static void track_stack_free(track_stack_t *stack) {
	free(stack->arr);
	*stack = track_stack_empty();
}

static track_t track_stack_pop(track_stack_t *stack) {
	//Safety null check, shouldn't happen
	if(stack == NULL)
		return track_none();

	//Stack is empty
	if(stack->len == 0)
		return track_none();

	//Reduce stack length and take last element of the stack
	stack->len -= 1;
	return stack->arr[stack->len];
}

static void track_stack_push(track_stack_t *stack, track_t track) {
	//Safety null check, shouldn't happen
	if(stack == NULL)
		return;

	//Don't add track_none to the stack, pop should only return track_none if stack is empty
	if(track.pos.dir == DIR_NONE)
		return;

	//If stack buffer is full, increase its size
	if(stack->len == stack->capacity) {
		stack->capacity += 16;
		stack->arr = realloc(stack->arr, stack->capacity * sizeof(track_t));
	}

	//Append as last element of the stack and increase its length
	stack->arr[stack->len] = track;
	stack->len += 1;
}

//Backtrack until we find a damaged trace we filled a type for, or until we run out of track.
//Return 1 in the former case, 0 in the latter
static bool_t track_go_back(track_stack_t *stack, track_t *track) {
	//Guaranteed to end when we run out of track since track_stack_pop with empty stack returns a dummy with length 0
	while(1) {
		*track = track_stack_pop(stack);
		if(track->pos.dir == DIR_NONE)
			return FALSE;
		if(track->tile == '.') {
			track->i += 1;
			return TRUE;
		}
	}
}

inline static bool_t track_build(map_t map, track_stack_t *stack, track_t *track, pos_t pos_start, uint_t max_length) {
	//If we haven't tried all possible types, store the track state before filling in a type
	track_stack_push(stack, *track);
	track->tile = pos_valid_tiles(track->pos, track->i);
	map.rows[track->pos.y][track->pos.x] = track->tile;

	//If the new tile makes any part of the map inaccessible, go back (should only go back 1 track state)
	if(flood_map(map, pos_start) != max_length)
		if(!track_go_back(stack, track))
			return FALSE;

	return TRUE;
}

//Move to the next tile on the track
//If the direction and current tile are inconsistent, go back
//If going back doesn't find a . to change the tile value for, return FALSE
inline static bool_t track_move(map_t map, track_stack_t *stack, track_t *track) {
	//Push current track before moving
	track_stack_push(stack, *track);

	//Try to cross the tile
	track->pos = pos_cross(track->pos, track->tile);
	if(track->pos.dir == DIR_NONE) {
		return track_go_back(stack, track);
	} else {
		//Update tile data after moving
		track->tile = map_get(map, track->pos.y, track->pos.x);
		track->i = 0;
		return TRUE;
	}
}

bool_t track_solve(map_t map) {
	track_stack_t stack = track_stack_empty();
	pos_t pos_start = map_find_start(map);
	uint_t max_length = map_max_length(map);

	track_t track = {pos_start, 'F', 0};
	track_move(map, &stack, &track);
	while(1) {
		//Check if the track has looped around
		if(track.pos.x == pos_start.x && track.pos.y == pos_start.y) {
			track_stack_free(&stack);
			return TRUE;
		}

		if(track.tile == '#') {
			//Can go splat at a wall or map edge if a bad tile is checked on a ., just go back
			//Always have something to pop since the first tile traversed is never #
			if(!track_go_back(&stack, &track)) {
				track_stack_free(&stack);
				return FALSE;
			}
		} else if(track.tile == '.') {
			if(track.i != 3) {
				if(!track_build(map, &stack, &track, pos_start, max_length)) {
					track_stack_free(&stack);
					return FALSE;
				}
			} else {
				//If none of the possible traces make sense, reset the tile and go back
				map.rows[track.pos.y][track.pos.x] = '.';
				if(!track_go_back(&stack, &track)) {
					track_stack_free(&stack);
					return FALSE;
				}
			}
		} else {
			//Try to move to the next tile
			if(!track_move(map, &stack, &track)) {
				track_stack_free(&stack);
				return FALSE;
			}
		}
	}
}
