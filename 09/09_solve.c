#include "09.h"

//Part 1 logic: fill in traces when they're the only possible types in that position, e.g.
//- If a trace is connected above and below, it must be a |
//- If a trace isn't connected above OR below, it must be a -

//Fill in an individual trace. Returns 1 if the tile was filled in
static bool_t solve_tile(map_t map, int y, int x) {
	if(map.rows[y][x] == '.') {
		char tile_u = map_get(map, y - 1, x);
		char tile_d = map_get(map, y + 1, x);
		char tile_l = map_get(map, y, x - 1);
		char tile_r = map_get(map, y, x + 1);

		bool_t tile_u_connects = (tile_u == '7' || tile_u == 'F' || tile_u == '|');
		bool_t tile_d_connects = (tile_d == 'J' || tile_d == 'L' || tile_d == '|');
		bool_t tile_l_connects = (tile_l == 'L' || tile_l == 'F' || tile_l == '-');
		bool_t tile_r_connects = (tile_r == 'J' || tile_r == '7' || tile_r == '-');
		bool_t tile_u_blocks   = (tile_u == '#' || tile_u == 'J' || tile_u == 'L' || tile_u == '-');
		bool_t tile_d_blocks   = (tile_d == '#' || tile_d == '7' || tile_d == 'F' || tile_d == '-');
		bool_t tile_l_blocks   = (tile_l == '#' || tile_l == 'J' || tile_l == '7' || tile_l == '|');
		bool_t tile_r_blocks   = (tile_r == '#' || tile_r == 'L' || tile_r == 'F' || tile_r == '|');

		if     ((tile_u_connects && tile_d_connects) || (tile_l_blocks && tile_r_blocks))
			map.rows[y][x] = '|';
		else if((tile_u_connects && tile_l_connects) || (tile_d_blocks && tile_r_blocks))
			map.rows[y][x] = 'J';
		else if((tile_u_connects && tile_r_connects) || (tile_d_blocks && tile_l_blocks))
			map.rows[y][x] = 'L';
		else if((tile_d_connects && tile_l_connects) || (tile_u_blocks && tile_r_blocks))
			map.rows[y][x] = '7';
		else if((tile_d_connects && tile_r_connects) || (tile_u_blocks && tile_l_blocks))
			map.rows[y][x] = 'F';
		else if((tile_l_connects && tile_r_connects) || (tile_u_blocks && tile_d_blocks))
			map.rows[y][x] = '-';

		//If none of the conditions were fulfilled, damaged trace cannot be filled in
		return (map.rows[y][x] != '.');
	}

	//Not a damaged trace, don't need to fill in
	return FALSE;
}

void solve_map(map_t map) {
	bool_t changed;

	//Keep going as long as any tiles are changed
	do {
		changed = FALSE;
		for(uint_t y = 0 ; y < map.h ; y++)
			for(uint_t x = 0 ; x < map.w ; x++)
				if(solve_tile(map, y, x))
					changed = TRUE;
	} while(changed);
}