#include "06.h"

//Part 1
//We need to take the connection info and build the 2D map with each node in its spot.
//First, parse the connection info into structure t_conn in file 06_conn.c
//Then, build an array of linked nodes based on the connection info in 06_node.c
//Finally, use the linked nodes to build the 2D map in 06_map.c
//With the complete 2D map, we can easily see the value of the node in the middle

int main(int argc, char **argv) {
	FILE *file = fopen(argv[1], "r");
	t_conns conns = read_conns(file);
	t_nodes nodes = build_nodes(conns);
	t_map map = build_map(nodes);

	position_map(map);

	free(nodes.nodes);
	free(map.nodes);
	fclose(file);
	return 0;
}
