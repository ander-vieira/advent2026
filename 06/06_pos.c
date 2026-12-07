#include "06.h"

//Part 2
//We need to calculate how to rotate, flip and translate the grid from part 1 so it matches some coordinates
//The coordinates that nodes 1, 2 and 3 need to match are given by subject
//We need to first determine rotation and flipping. For this, we need magnitudes that don't change with translation.
//We can take the RELATIVE vectors between node 1 and nodes 2,3: xy12, xy13.
//These vectors are affected by rotation in simple ways, call them transformation modes:
//0 Nothing          (x,y)
//1 Flip X           (-x,y)
//2 Flip Y           (x,-y)
//3 Flip X + flip Y  (-x,-y)
//4 90º              (-y,x)
//5 Flip X + 90º     (-y,-x)
//6 Flip Y + 90º     (y,x)
//7 All three        (y,-x)
//By checking which of these 8 transformation modes matches the required values of xy12 and xy13,
//we determine that mode must be used to translate the coordinates for node 2026 and get the result.
//Once that mode is determined, we transform the coordinates of node 1 using this mode
//and substract them from the coordinates given by the subject for that node to get the translation vector.
//Then with transformation mode and translation vector, we get the coordinates for node 2026 in the current grid
//and obtain the final result.
//Note when transforming the vectors for nodes 1 and 2026, the above formulas must be modified to account
//for their position within the grid, which doesn't happen for relative vectors:
//0 Nothing          (x,y)
//1 Flip X           (w-1-x,y)
//2 Flip Y           (x,h-1-y)
//3 Flip X + flip Y  (w-1-x,h-1-y)
//4 90º              (h-1-y,x)
//5 Flip X + 90º     (h-1-y,w-1-x)
//6 Flip Y + 90º     (y,x)
//7 All three        (y,w-1-x)

//These values are GIVEN BY THE SUBJECT, copy them into 06_values.c like this:
//  #include "06.h"
//  const t_xy required_xy[3] = {{<node 1 coords>}, {<node 2 coords>}, {<node 3 coords>}};
extern const t_xy required_xy[];

//Apply a transformation with given mode and grid size
//Relative vectors are transformed with grid sizes set to 0
static t_xy apply_transform(t_xy pos, uchar mode, uint w, uint h) {
	if(mode == 0)//No transform
		return (t_xy){pos.x, pos.y};
	else if(mode == 1)//Flip X
		return (t_xy){w - pos.x, pos.y};
	else if(mode == 2)//Flip Y
		return (t_xy){pos.x, h - pos.y};
	else if(mode == 3)//Flip X + Flip Y
		return (t_xy){w - pos.x, h - pos.y};
	else if(mode == 4)//90º
		return (t_xy){h - pos.y, pos.x};
	else if(mode == 5)//Flip X + 90º
		return (t_xy){h - pos.y, w - pos.x};
	else if(mode == 6)//Flip Y + 90º
		return (t_xy){pos.y, pos.x};
	else if(mode == 7)//Flip X + Flip Y + 90º
		return (t_xy){pos.y, w - pos.x};
}

void position_map(t_map map) {
	//Calculate relative vectors xy12 and xy13 (required_xy is declared above, see instructions)
	const t_xy required_xy12 = {required_xy[1].x - required_xy[0].x, required_xy[1].y - required_xy[0].y};
	const t_xy required_xy13 = {required_xy[2].x - required_xy[0].x, required_xy[2].y - required_xy[0].y};

	//Get coordinates from the computed map and calculate the relative vectors as well
	const t_xy current_xy[3] = {find_node(map, 1), find_node(map, 2), find_node(map, 3)};
	const t_xy current_xy12 = {current_xy[1].x - current_xy[0].x, current_xy[1].y - current_xy[0].y};
	const t_xy current_xy13 = {current_xy[2].x - current_xy[0].x, current_xy[2].y - current_xy[0].y};

	//Check each transformation mode
	for(uchar mode = 0 ; mode < 8 ; mode++) {
		//Transform the relative vectors
		const t_xy trans_xy12 = apply_transform(current_xy12, mode, 0, 0);
		const t_xy trans_xy13 = apply_transform(current_xy13, mode, 0, 0);

		//Compared the transformed relative vectors to the expected ones
		if(trans_xy12.x == required_xy12.x && trans_xy12.y == required_xy12.y
		&& trans_xy13.x == required_xy13.x && trans_xy13.y == required_xy13.y) {
			//Transform coordinates for node 1 with correct mode
			const t_xy trans_xy1 = apply_transform(current_xy[0], mode, map.w, map.h);
			//Get translation by substracting expected node 1 coordinates from transformed ones
			const t_xy translation = {required_xy[0].x - trans_xy1.x, required_xy[0].y - trans_xy1.y};
			//Get the node 2026 coordinates, transform and translate
			const t_xy current_xy26 = find_node(map, 2026);
			const t_xy trans_xy26 = apply_transform(current_xy26, mode, map.w, map.h);
			printf("Part 2 result: (%d,%d)\n", trans_xy26.x + translation.x, trans_xy26.y + translation.y);
		}
	}
}
