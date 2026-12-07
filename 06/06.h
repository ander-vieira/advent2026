#ifndef GUARD_06_H
#define GUARD_06_H

#include <stdlib.h>
#include <stdio.h>

typedef unsigned char uchar;
typedef unsigned int uint;

#define BUFSIZE 256
#define BUFSTEP 16

typedef struct s_conn {
	uint node;
	uint links[4];
} t_conn;

typedef struct s_conns {
	t_conn *conns;
	uint len;
	uint capacity;
} t_conns;

typedef struct s_node {
	uint node;
	struct s_node *links[4];
} t_node;

typedef struct s_nodes {
	t_node *nodes;
	uint len;
} t_nodes;

typedef struct s_map {
	t_node **nodes;
	uint w;
	uint h;
} t_map;

typedef struct s_xy {
	int x;
	int y;
} t_xy;

//06_conn.c
t_conns read_conns(FILE *file);
t_conn *get_conn(t_conns *conns, uint node);

//06_node.c
t_nodes build_nodes(t_conns conns);
uchar is_corner_node(t_node *node);
uchar is_edge_node(t_node *node);
t_node *get_corner_node(t_nodes nodes);

//06_map.c
t_map build_map(t_nodes nodes);
t_xy find_node(t_map map, uint node);

//06_pos.c
void position_map(t_map map);

#endif
