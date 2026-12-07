#include "06.h"

//Find a node that exists in the array of linked nodes, or create it if it doesn't exist yet
static t_node *find_or_add_node(t_nodes nodes, uint *filled, uint node) {
	if(node == 0)
		return NULL;

	for(uint i = 0 ; i < *filled ; i++)
		if(nodes.nodes[i].node == node)
			return nodes.nodes + i;
	
	nodes.nodes[*filled] = (t_node){node, {NULL, NULL, NULL, NULL}};
	return nodes.nodes + (*filled)++;
}

//Add a new link to a node
static void add_link_to_node(t_node *node, t_node *link) {
	for(uint j = 0 ; j < 4 ; j++) {
		if(node->links[j] == link)
			fprintf(stderr, "ERROR: duplicate link is not allowed\n");
		else if(node->links[j] == NULL) {
			node->links[j] = link;
			return;
		}
	}
	fprintf(stderr, "ERROR: more than 4 links per node is not allowed\n");
}

t_nodes build_nodes(t_conns conns) {
	t_nodes nodes = {calloc(conns.len, sizeof(t_node)), conns.len};
	uint filled = 0;

	for(uint i = 0 ; i < nodes.len ; i++) {
		t_node *node = find_or_add_node(nodes, &filled, conns.conns[i].node);

		if(node == NULL)
			fprintf(stderr, "ERROR: node 0 is not allowed\n");

		for(uint j = 0 ; j < 4 ; j++) {
			t_node *link = find_or_add_node(nodes, &filled, conns.conns[i].links[j]);
			if(link != NULL) {
				//Link the nodes both ways
				add_link_to_node(node, link);
				add_link_to_node(link, node);
			}
		}
	}

	free(conns.conns);
	return nodes;
}

uchar is_corner_node(t_node *node) {
	return node != NULL && node->links[2] == NULL;
}

uchar is_edge_node(t_node *node) {
	return node != NULL && node->links[2] != NULL && node->links[3] == NULL;
}

t_node *get_corner_node(t_nodes nodes) {
	for(uint i = 0 ; i < nodes.len ; i++)
		if(is_corner_node(nodes.nodes + i))
			return nodes.nodes + i;

	fprintf(stderr, "ERROR: could not find corner node\n");
	return NULL;
}
