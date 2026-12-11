#include "09.h"

static ulong_t time_tile(char tile) {
	if(tile == '|')
		return 2;
	else if(tile == '-')
		return 3;
	else if(tile == 'F')
		return 5;
	else if(tile == '7')
		return 7;
	else if(tile == 'L')
		return 11;
	else if(tile == 'J')
		return 13;
	else
		return 0;
}

static ulong_t time_position(uint_t y, uint_t x) {
	return 1 + y + 1000 * x;
}

ulong_t time_map(map_t map) {
	ulong_t result = 0;

	for(uint_t y = 0 ; y < map.h ; y++)
		for(uint_t x = 0 ; x < map.w ; x++) {
			result += time_tile(map.rows[y][x]) * time_position(y, x);
		}

	return result;
}