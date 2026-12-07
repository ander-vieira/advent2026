#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef unsigned char uchar;
typedef unsigned int uint;

#define BUFSIZE 256

uchar mget(uchar *map, uint mapsize, uint row, uint col) {
	return map[row * mapsize + col];
}

void mset(uchar *map, uint mapsize, uint row, uint col, char c) {
	map[row * mapsize + col] = (c == '#') ? 1 : 0;
}

//Part 1
//Squares are grid-aligned. This means squares are defined by their size:
// Size 1        Size 2              Size 3
//  ##            # #                 #  #
//  ##
//                # #
//                                    #  #
//We need to check for squares that have the top-left corner at position (row, col)
//Since it's always the top-left corner we don't risk counting squares twice
//We stop counting when the square leaves the edge of the map: row + size >= mapsize or col + size >= mapsize

uint count_squares_1(uchar *map, uint mapsize, uint row, uint col) {
	uint result = 0;
	uint maxsize = col < row ? mapsize - row : mapsize - col;

	for(uint size = 1 ; size < maxsize ; size++)
		if(mget(map, mapsize, row, col)
		&& mget(map, mapsize, row + size, col)
		&& mget(map, mapsize, row, col + size)
		&& mget(map, mapsize, row + size, col + size))
			result++;

	return result;
}

//Part 2: electric boogaloo
//Squares are NOT grid-aligned, but are still squares. This means squares are now defined by a VECTOR
//This vector gives the relative position of ONE of the other corners, relative to the top-left
//We still assume the top-left corner is our starting tile to avoid duplication, but top-left is more loosely defined
//We define top-left as the square from which all squares are EITHER down or right.
//So if we consider size of the square as (y,x) our coordinates for the corners are:
//- row, col
//- row + y, col + x
//- row + x, col - y (vector (x,-y) is perpendicular to (y,x) so it's a square)
//- row + y + x, col + x - y
//With these definitions we also assume y>=0 x>0, which prevents all duplication.
//Note cases with y=0 match the previous grid-aligned squares from part 1 with size=x
//   Size (1,1)       Size (1,2)           Size (2,2)          Size(0,3)      Size(2,1)
//      #                #                   #                  #  #             #
//     # #                 #                                                   #
//      #               #                  #   #                                  #
//                        #                                     #  #            #
//                                           #
//To stop counting, we need to check if any of the corners are outside the map.
//row + y can be outside the map, col + x can be outside the map
//row + x can be outside the map, col - y can be outside the map
//row + y + x can be outside the map, col + x - y can be outside the map
//Note if row + y + x is inside the map, row + y and row + x always are since y, x >= 0
//Note if col + x is inside the map's right boundary, col + x - y also is
//Note if col - y is inside the map's left boundary, col + x - y also is
//Thus conditions: y + x < mapsize - row, x < mapsize - col, y <= col

uint count_squares_2(uchar *map, uint mapsize, uint row, uint col) {
	uint result = 0;
	uint maxx = mapsize - col;
	uint maxxy = mapsize - row;

	for(uint x = 1 ; x < maxx ; x++)
		for(uint y = 0 ; y <= col && x + y < maxxy ; y++)
			if(mget(map, mapsize, row, col)
			&& mget(map, mapsize, row + y, col + x)
			&& mget(map, mapsize, row + x, col - y)
			&& mget(map, mapsize, row + x + y, col + x - y))
				result++;

	return result;
}

//Count squares starting from each tile in the map, for a given function that counts squares
uint count_squares(uchar *map, uint mapsize, uint (*fun)(uchar *, uint, uint, uint)) {
	uint result = 0;

	for(uint row = 0 ; row < mapsize ; row++)
		for(uint col = 0 ; col < mapsize ; col++)
			result += fun(map, mapsize, row, col);

	return result;
}

int main(int argc, char **argv) {
	char line[BUFSIZE];
	uchar *map = NULL;
	uint mapsize;
	uint row, col;

	FILE *file = fopen(argv[1], "r");

	//Read the map from the file
	row = 0;
	while(fgets(line, sizeof(line), file)) {
		//If first row, initialize the dynamic memory for the map
		if(map == NULL) {
			mapsize = (strchr(line, '\n') - line);
			map = calloc(mapsize * mapsize, sizeof(char));
		}

		//Store line in map, converting trees (#) to 1 and space (.) to 0
		for(col = 0 ; col < mapsize ; col++)
			mset(map, mapsize, row, col, line[col]);
		
		row++;
	}

	//Sanity check: map must be square
	if(row != mapsize) {
		fprintf(stderr, "Map is not square!!!\n");
		free(map);
		return 1;
	}

	//With map in memory, check for squares
	printf("Part 1: %u\n", count_squares(map, mapsize, count_squares_1));
	printf("Part 2: %u\n", count_squares(map, mapsize, count_squares_2));

	free(map);
	fclose(file);
	return 0;
}