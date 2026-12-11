#include "09.h"

//Flood fill the map. Returns the number of visited tiles (to check that no tiles are isolated from the main track)
uint_t flood_map(map_t map, pos_t pos_start) {
	pos_stack_t stack = pos_stack_empty();
	uint_t visited_num = 0;

	bool_t *visited = malloc(map.w * map.h * sizeof(bool_t));
	for(uint_t i = 0 ; i < map.w * map.h ; i++)
		visited[i] = FALSE;

	//Push the starting position
	pos_stack_push(&stack, pos_start);

	//Pop tiles from the stack until there are none left
	pos_t pos;
	while((pos = pos_stack_pop(&stack)).dir != DIR_NONE) {
		char tile = map_get(map, pos.y, pos.x);

		//If the tile is an obstacle, out of bounds, or was already visited, do nothing
		if(tile == '#' || visited[pos.y * map.w + pos.x])
			continue;
		
		if(tile == '.') {
			//Mark the tile as visited
			visited[pos.y * map.w + pos.x] = TRUE;
			visited_num += 1;

			//For each possible valid trace tile, cross it and push the tile on the other side.
			//If this cross leads to an inconsistent tile (i.e. - leads right to a | tile),
			//that tile will be skipped and not count as visited when it is popped
			for(uchar_t i = 0 ; i < 3 ; i++)
				pos_stack_push(&stack, pos_cross(pos, pos_valid_tiles(pos, i)));
		} else {
			//Only mark the tile as visited if the direction and tile are consistent
			pos_t new_pos = pos_cross(pos, tile);
			if(new_pos.dir != DIR_NONE) {
				visited[pos.y * map.w + pos.x] = TRUE;
				visited_num += 1;
			}

			//Cross the valid trace tile and push the tile on the other side
			pos_stack_push(&stack, new_pos);
		}
	}

	free(stack.arr);
	free(visited);
	return visited_num;
}
