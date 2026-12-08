#ifndef GUARD_07_H
#define GUARD_07_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef unsigned int uint;

typedef struct s_keys {
	char **arr;
	uint len;
	uint capacity;
} t_keys;

typedef struct s_line {
	unsigned char type;
	uint key;
	union {
		struct {
			int x;
			int y;
		} at;
		struct {
			int x;
			int y;
			uint key;
		} from;
		struct {
			uint key1;
			uint key2;
		} between;
	};
} t_line;

typedef struct s_lines {
	t_line *arr;
	uint len;
	uint capacity;
} t_lines;

typedef struct s_data {
	t_keys keys;
	t_lines lines;
} t_data;

typedef long *t_row;

typedef struct s_matrix {
	t_row *rows;
	uint w;
	uint h;
} t_matrix;

#define BUFSIZE 256
#define BUFSTEP 16

#define KEY1 "SHOVEL"
#define KEY2 "X"
#define KEY_NONE 0xFFFFFFFF

#define TYPE_AT 0
#define TYPE_FROM 1
#define TYPE_BETWEEN 2

//07_keys.c
uint keys_add(t_keys *keys, char *buf);
uint keys_find(t_keys *keys, char *value);
void keys_free(t_keys *keys);

//07_lines.c
void lines_add(t_lines *lines, t_line line);
void lines_free(t_lines *lines);

//07_matrix.c
void solve_data(t_data *data);

//07_parse.c
t_data parse_data(FILE *file);

#endif
