#include "07.h"

void lines_add(t_lines *lines, t_line line) {
	if(lines->len == lines->capacity) {
		lines->capacity += BUFSTEP;
		t_line *new_arr = calloc(lines->capacity, sizeof(t_line));

		for(uint i = 0 ; i < lines->len ; i++)
			new_arr[i] = lines->arr[i];

		free(lines->arr);
		lines->arr = new_arr;
	}
		
	lines->arr[lines->len] = line;
	lines->len++;
}

void lines_free(t_lines *lines) {
	free(lines->arr);
	*lines = (t_lines){NULL, 0, 0};
}
