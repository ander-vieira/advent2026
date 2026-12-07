#include <stdio.h>

typedef unsigned int uint;

//Convert letter to position as index
unsigned char getpos(char c) {
	if(c == 'r') return 0;
	if(c == 'o') return 1;
	if(c == 'y') return 2;
	if(c == 'g') return 3;
	if(c == 'b') return 4;
	if(c == 'v') return 5;
	return 255;
}

int main(int argc, char **argv) {
	char c;
	unsigned char pos = 0, newpos;
	uint distance = 0;
	uint maxDistance;
	uint count[6];

	FILE *file = fopen(argv[1], "r");

	for(uint i = 0 ; i < 6 ; i++) count[i] = 0;

	while(fread(&c, sizeof(char), 1, file)) {
		newpos = getpos(c);
		if(newpos == 255) break;

		//Count waypoints of each type for part 2
		count[newpos] += 1;

		//Calculate distance to next waypoint
		if(newpos > pos) distance += newpos - pos;
		else distance += newpos + 6 - pos;

		pos = newpos;
	}

	//Part 1: distance traveled by the actual program
	printf("Part 1 result: %u\n", distance);

	//Part 2:
	//If starting from a 'r', the largest distance will always be another 'r' as long as any remain
	//So max distance += 6 * number of 'r'
	//Then the largest distance is 5 to a 'v', then 6 to each other 'v'
	//So max distance += 6 * number of 'v' - 1
	//Repeat for the other 4, then total distance is
	//6 * number of all letters - 5
	//Unless there's no 'o', then it's only -4, if there's also no 'y', -3, etc.
	//If there's an 'o' and no 'y', max distance for 'o's will be
	//6 * number of 'o' - 2
	//Thus total distance will STILL be 6 * number of all letters - 5, even if other letters are missing

	for(uint i = 0 ; i < 6 ; i++) maxDistance += 6 * count[i]; //Sum 6 for each letter
	for(uint i = 1 ; i < 6 ; i++) {
		if(count[i] == 0)
			maxDistance += 1; //Add 1 for each letter missing in order: 'o' then 'y' then 'g' etc.
		else
			break; //Stop if ANY are not missing
	}
	maxDistance -= 5; //Substract the 5

	//Part 2: distance traveled by the theoretical optimal program
	printf("Part 2 result: %u\n", maxDistance);

	fclose(file);
	return 0;
}