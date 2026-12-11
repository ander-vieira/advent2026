#include "09.h"

static void map_add_row(map_t *map, row_t row) {
	map->rows = realloc(map->rows, (map->h + 1) * sizeof(row_t *));
	map->rows[map->h] = row;
	map->h++;
}

pos_t map_find_start(map_t map) {
	for(uint_t y = 0 ; y < map.h ; y++)
		for(uint_t x = 0 ; x < map.w ; x++)
			if(map_get(map, y, x) == 'F')
				//Start on the F, moving left, thus the first move will be down
				return (pos_t){y, x, DIR_LEFT};
	
	return pos_none();
}

void map_free(map_t *map) {
	for(uint_t y = 0 ; y < map->h ; y++)
		free(map->rows[y]);
	free(map->rows);
	*map = (map_t){NULL, 0, 0};
}

char map_get(map_t map, int y, int x) {
	if(y < 0 || y >= map.h || x < 0 || x >= map.w)
		return '#';
	return map.rows[y][x];
}

uint_t map_max_length(map_t map) {
	uint_t max_length = map.w * map.h;

	for(uint_t y = 0 ; y < map.h ; y++)
		for(uint_t x = 0 ; x < map.w ; x++)
			if(map.rows[y][x] == '#')
				max_length -= 1;
	
	return max_length;
}

map_t map_parse(char *filename) {
	map_t map = {NULL, 0, 0};
	FILE *file = fopen(filename, "r");
	char buf[BUFSIZE];

	while(fgets(buf, BUFSIZE, file)) {
		if(map.w == 0)
			map.w = strchr(buf, '\n') - buf;
		
		row_t row = malloc(map.w * sizeof(char));
		for(uint_t x = 0 ; x < map.w ; x++)
			row[x] = buf[x];
		
		map_add_row(&map, row);
	}

	fclose(file);
	return map;
}
