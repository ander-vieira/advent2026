#ifndef GUARD_09_H
#define GUARD_09_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef unsigned char uchar_t;
typedef unsigned int uint_t;
typedef unsigned long ulong_t;

typedef enum : unsigned char {
	FALSE,
	TRUE
} bool_t;

typedef char *row_t;
typedef struct {
	row_t *rows;
	uint_t w;
	uint_t h;
} map_t;

typedef enum : unsigned char {
	DIR_NONE,
	DIR_UP,
	DIR_DOWN,
	DIR_LEFT,
	DIR_RIGHT
} dir_t;
typedef struct {
	int y;
	int x;
	dir_t dir;
} pos_t;
typedef struct {
	pos_t *arr;
	size_t len;
	size_t capacity;
} pos_stack_t;

typedef struct {
	pos_t pos;
	char tile;
	uchar_t i;
} track_t;
typedef struct {
	track_t *arr;
	size_t len;
	size_t capacity;
} track_stack_t;

#define BUFSIZE 256

//09_flood.c
uint_t flood_map(map_t map, pos_t start);

//09_map.c
pos_t map_find_start(map_t map);
void map_free(map_t *map);
char map_get(map_t map, int y, int x);
uint_t map_max_length(map_t map);
map_t map_parse(char *filename);

//09_pos.c
pos_t pos_cross(pos_t pos, char tile);
pos_t pos_none(void);
pos_stack_t pos_stack_empty(void);
pos_t pos_stack_pop(pos_stack_t *stack);
void pos_stack_push(pos_stack_t *stack, pos_t pos);
char pos_valid_tiles(pos_t pos, uint_t i);

//09_solve.c
void solve_map(map_t map);

//09_time.c
ulong_t time_map(map_t map);

//09_track.c
bool_t track_solve(map_t map);

#endif