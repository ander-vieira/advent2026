#include "09.h"

int main(int argc, char **argv) {
	map_t map = map_parse(argv[1]);

	solve_map(map);

	printf("Part 1 result: %lu\n", time_map(map));

	if(!track_solve(map)) fprintf(stderr, "ERROR could not fully solve map for part 2\n");

	printf("Part 2 result: %lu\n", time_map(map));

	map_free(&map);
	return 0;
}
