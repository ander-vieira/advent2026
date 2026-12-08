#include "07.h"

static void swap_rows(t_matrix matrix, uint y1, uint y2) {
	if(y1 >= matrix.h || y2 >= matrix.h || y1 == y2)
		return;

	t_row swap = matrix.rows[y1];
	matrix.rows[y1] = matrix.rows[y2];
	matrix.rows[y2] = swap;
}

static t_matrix build_matrix(t_data *data) {
	t_matrix matrix = {NULL, data->keys.len + 2, data->lines.len};
	uint keys_len = data->keys.len;

	matrix.rows = calloc(matrix.h, sizeof(t_row));
	for(int y = 0 ; y < matrix.h ; y++) {
		//Initialize each row
		matrix.rows[y] = calloc(matrix.w, sizeof(long));
		for(uint x = 0 ; x < matrix.w ; x++)
			matrix.rows[y][x] = 0;
		
		//Write the row based on the line
		t_line *line = &data->lines.arr[y];
		if(line->type == TYPE_AT) {
			matrix.rows[y][line->key] = 1;
			matrix.rows[y][keys_len] = line->at.x;
			matrix.rows[y][keys_len + 1] = line->at.y;
		} else if(line->type == TYPE_FROM) {
			matrix.rows[y][line->key] = 1;
			matrix.rows[y][line->from.key] = -1;
			matrix.rows[y][keys_len] = line->from.x;
			matrix.rows[y][keys_len + 1] = line->from.y;
		} else if(line->type == TYPE_BETWEEN) {
			matrix.rows[y][line->key] = 2;
			matrix.rows[y][line->between.key1] = -1;
			matrix.rows[y][line->between.key2] = -1;
		}
	}

	return matrix;
}

static long gcd(long n1, long n2) {
	if(n1 < 0) n1 = -n1;
	if(n2 < 0) n2 = -n2;

	long temp;

	while (n2 != 0) {
		temp = n2;
		n2 = n1 % n2;
		n1 = temp;
	}

	return n1;
}

static void normalize_row(t_matrix matrix, uint y) {
	//Calculate GCD of the row
	long g = 0;
	for(uint x = 0 ; x < matrix.w ; x++)
		g = gcd(g, matrix.rows[y][x]);

	if(g != 0 && g != 1) {
		//Divide each element by GCD
		for(uint x = 0 ; x < matrix.w ; x++) {
			if(matrix.rows[y][x] % g != 0)
				fprintf(stderr, "ERROR: bad GCD calculation %ld", g);
			matrix.rows[y][x] /= g;
		}
	}
}

//Replace each row other than r with a new row with element [c] = 0
static void remove_column_from_matrix(t_matrix matrix, uint c, uint r) {
	for(uint y = 0 ; y < matrix.h ; y++) {
		long yc = matrix.rows[y][c];
		if(y != r && yc != 0) {
			for(uint x = 0 ; x < matrix.w ; x++)
				matrix.rows[y][x] = matrix.rows[y][x] * matrix.rows[r][c] - yc * matrix.rows[r][x];

			normalize_row(matrix, y);
		}
	}
}

//Solve a column: swap row r with a row that has a nonzero [c] element, then remove [c] element from every other row
static void solve_matrix_column(t_matrix matrix, uint c, uint *r) {
	for(uint y = *r ; y < matrix.h ; y++)
		if(matrix.rows[y][c] != 0) {
			//Swap rows r and y then remove column [c] from every row other than r
			swap_rows(matrix, *r, y);
			remove_column_from_matrix(matrix, c, *r);
			*r += 1;
			break;
		}
}

static void solve_matrix(t_matrix matrix) {
	//Solve each column then move to the next one; only move to next row if found nonzero [c] element to swap with
	for(uint c = 0, r = 0 ; c < matrix.w - 2 && r < matrix.h ; c++)
		solve_matrix_column(matrix, c, &r);
}

static void solve_key(t_data *data, t_matrix matrix, char *value) {
	uint key = keys_find(&data->keys, value);
	if(key == KEY_NONE)
		fprintf(stderr, "Key %s not found\n", value);

	uint y;
	for(y = 0 ; y < matrix.h ; y++) {
		if(matrix.rows[y][key] != 0) {
			uint x;
			for(x = 0 ; x < key ; x++)
				if(matrix.rows[y][x] != 0) break;
			if(x != key) continue;

			for(x = key + 1 ; x < matrix.w - 2 ; x++)
				if(matrix.rows[y][x] != 0) break;
			if(x != matrix.w - 2) break;

			long resultx = matrix.rows[y][matrix.w - 2] / matrix.rows[y][key];
			long resulty = matrix.rows[y][matrix.w - 1] / matrix.rows[y][key];
			printf("Key %s is at: (%ld,%ld)\n", value, resultx, resulty);
			return;
		}
	}

	if(y == matrix.h)
		fprintf(stderr, "Key %s is a free variable\n", value);
	else
		fprintf(stderr, "Key %s is a pivot variable on row %u but depends on free variables\n", value, y);
}

static void free_matrix(t_matrix *matrix) {
	for(uint y = 0 ; y < matrix->h ; y++)
		free(matrix->rows[y]);
	free(matrix->rows);
	*matrix = (t_matrix){NULL, 0, 0};
}

void solve_data(t_data *data) {
	t_matrix matrix = build_matrix(data);

	solve_matrix(matrix);

	solve_key(data, matrix, KEY1);
	solve_key(data, matrix, KEY2);

	free_matrix(&matrix);
}
