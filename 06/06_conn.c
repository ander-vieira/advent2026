#include "06.h"

//Parse a line of the input into a connection struct
static t_conn parse_line(char *line) {
	t_conn conn;
	uint offset = 0;

	if(sscanf(line, "%u-%u%n", &conn.node, &conn.links[0], &offset) == 2 && offset != 0)
		line += offset;
	else
		fprintf(stderr, "ERROR: Bad formatting %s\n", line);

	for(uint i = 1 ; i < 4 ; i++) {
		if(sscanf(line, ",%u%n", &conn.links[i], &offset) == 1 && offset != 0)
			line += offset;
		else
			conn.links[i] = 0;
	}

	return conn;
}

//Add a connection struct into a dynamically allocated buffer (since we don't know how many lines there are)
static void add_conn(t_conns *conns, t_conn conn) {
	//If buffer at capacity, increase size
	if(conns->len == conns->capacity) {
		conns->capacity += BUFSTEP;
		t_conn *new_conns = calloc(conns->capacity, sizeof(t_conn));

		for(uint i = 0 ; i < conns->len ; i++)
			new_conns[i] = conns->conns[i];
		
		free(conns->conns);
		conns->conns = new_conns;
	}

	//Add new value
	conns->conns[conns->len] = conn;
	conns->len++;
}

//The input can have nodes that are referenced by other nodes' connections but lack their own lines
//So we add them here to ensure EVERY node in the grid has a connection struct
static void build_leaves(t_conns *conns) {
	for(uint i = 0 ; i < conns->len ; i++)
		for(uint j = 0 ; j < 4 ; j++)
			if(conns->conns[i].links[j] != 0 && get_conn(conns, conns->conns[i].links[j]) == NULL)
				add_conn(conns, (t_conn){conns->conns[i].links[j], {0, 0, 0, 0}});
}

t_conns read_conns(FILE *file) {
	char line[BUFSIZE];

	t_conns conns = {NULL, 0, 0};

	while(fgets(line, BUFSIZE, file)) {
		add_conn(&conns, parse_line(line));
	}

	build_leaves(&conns);

	return conns;
}

t_conn *get_conn(t_conns *conns, uint node) {
	if(node == 0)
		return NULL;

	for(uint i = 0 ; i < conns->len ; i++)
		if(conns->conns[i].node == node)
			return conns->conns + i;

	return NULL;
}
