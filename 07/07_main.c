#include "07.h"

static void data_free(t_data *data) {
	keys_free(&data->keys);
	lines_free(&data->lines);
}

int main(int argc, char **argv) {
	FILE *file = fopen(argv[1], "r");
	t_data data = parse_data(file);
	fclose(file);

	solve_data(&data);

	data_free(&data);
	return 0;
}
