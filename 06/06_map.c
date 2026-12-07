
#include "06.h"

static uint get_edge_length(t_node *current, t_node *previous) {
	uint length = 2;
	while(!is_corner_node(current)) {
		uint j;
		for(j = 0 ; j < 4 ; j++)
			if(current->links[j] != previous && (is_edge_node(current->links[j]) || is_corner_node(current->links[j]))) {
				previous = current;
				current = current->links[j];
				length++;
				break;
			}
		if(j == 4)
			fprintf(stderr, "ERROR: can't find next edge node\n");
	}

	return length;
}

static t_node *get_map_node(t_map map, uint x, uint y) {
	if(x < 0 || x >= map.w || y < 0 || y >= map.h)
		return NULL;

	return map.nodes[y * map.w + x];
}

static void set_map_node(t_map map, uint x, uint y, t_node *node) {
	map.nodes[y * map.w + x] = node;
}

static void build_first_line(t_map map, t_node *corner) {
	t_node *current = corner->links[0];
	t_node *previous = corner;

	set_map_node(map, 0, 0, corner);
	set_map_node(map, 1, 0, current);

	uint x = 2;
	while(!is_corner_node(current)) {
		uint j;
		for(j = 0 ; j < 4 ; j++)
			if(current->links[j] != previous && (is_edge_node(current->links[j]) || is_corner_node(current->links[j]))) {
				previous = current;
				current = current->links[j];
				set_map_node(map, x, 0, current);
				x++;
				break;
			}
		if(j == 4)
			fprintf(stderr, "ERROR: can't find next edge node\n");
	}
	
	if(x != map.w)
		fprintf(stderr, "ERROR: crawled map edge doesn't match computed size\n");
}

static void build_other_lines(t_map map) {
	for(uint y = 0 ; y < map.h - 1 ; y++) {
		for(uint x = 0 ; x < map.w ; x++) {
			t_node *current = get_map_node(map, x, y);
			set_map_node(map, x, y + 1, NULL);
			for(uint j = 0 ; j < 4 ; j++) {
				if(current->links[j] != NULL
				&& current->links[j] != get_map_node(map, x - 1, y)
				&& current->links[j] != get_map_node(map, x + 1, y)
				&& current->links[j] != get_map_node(map, x, y - 1)) {
					if(get_map_node(map, x, y + 1) != NULL)
						fprintf(stderr, "ERROR: two free links when building map downwards, (%u,%u)\n", x, y + 1);
					
					set_map_node(map, x, y + 1, current->links[j]);
				}
			}
			if(get_map_node(map, x, y + 1) == NULL)
				fprintf(stderr, "ERROR: map node not assigned when building map downwards, (%u,%u)\n", x, y + 1);
		}
	}
}

t_map build_map(t_nodes nodes) {
	t_map map;

	t_node *corner = get_corner_node(nodes);

	map.w = get_edge_length(corner->links[0], corner);
	map.h = get_edge_length(corner->links[1], corner);
	map.nodes = calloc(map.w * map.h, sizeof(t_node *));

	build_first_line(map, corner);

	build_other_lines(map);

	if(map.h % 2 == 0)
		fprintf(stderr, "ERROR: map size is even, no single node sits in the middle\n");

	printf("Part 1 result: %u\n", get_map_node(map, map.w / 2, map.h / 2)->node);

	return map;
}

t_xy find_node(t_map map, uint node) {

	for(uint y = 0 ; y < map.h ; y++)
		for(uint x = 0 ; x < map.w ; x++)
			if(get_map_node(map, x, y)->node == node)
				return (t_xy){x, y};
	
	return (t_xy){0, 0};
}