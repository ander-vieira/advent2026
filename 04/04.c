#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef unsigned char uchar;
typedef unsigned int uint;

#define BUFSIZE 10

//Part 1
//The goal is to find, for each barcode, the smallest instruction size that can generate it
//Instructions are repeated periodically, so an instruction of size 3 will generate the same character every 3
//The catch is a ? character means we don't care
//So if every 3 characters are either the same (e.g. all 'b') OR '?', a size 3 instruction WILL work
//So we check for size 1, then size 2, then 3 etc.
//For size 3, we check characters 0,3,6,9... of the barcode, and ALL must be the first non-? we find or ?
//We check 1,4,7,10... and do the same thing, and we repeat for 2,5,8,11...
//If ALL of the subsets fulfill the condition, we return that instruction size
//Then just add the sizes for each instruction

//Checks whether an instruction of the given size can generate the barcode 
uchar check_instruction_size(char *line, size_t len, uint size) {
	for(uint offset = 0 ; offset < size ; offset++) {
		char valid = 0;//Character to validate against, only filled when one is found in sequence

		//Check characters starting at offset, increasing by size
		for(uint i = offset ; i < len ; i += size) {
			char c = line[i];

			//'?' is not checked at all (neither are other values but they're not in the input so...)
			if(c == 'r' || c == 'o' || c == 'y' || c == 'g' || c == 'b' || c == 'v') {
				if(valid == 0) valid = c;//If no valid char has been detected yet, set it
				else if(valid != c) return 0;//If another valid char was detected and this one doesn't match, size doesn't work
			}
		}
	}

	return 1;
}

//Checks increasing instruction sizes until it finds one that fits the barcode
uint calculate_instructions(char *line) {
	size_t len = strlen(line);

	for(uint size = 1 ; size < len ; size++)
		if(check_instruction_size(line, len, size))
			return size;

	return len;
}

//Part 2
//Same thing but hold every barcode in memory and process them together
//We can just dump all the lines into a single big buffer, stripping the newlines
//Hopefully the input isn't too big to hold in memory :)

//Strip newlines from each line
void remove_newline(char *line) {
	char *ptr = strchr(line, '\n');
	if(ptr != NULL)
		*ptr = '\0';
}

//Add a line to the dynamic buffer, reallocating it if needed
//Be VERY careful not to miss any characters due to buffer size (ensure there's room for \0 at the end)
void add_to_total(char **total, uint *total_size, char *line) {
	uint total_len = *total != NULL ? strlen(*total) : 0;
	uint line_len = strlen(line);

	if(total_len + line_len + 1 > *total_size) {
		*total_size += BUFSIZE;
		char *new_total = calloc(*total_size, sizeof(char));
		if(*total != NULL)
			strlcpy(new_total, *total, *total_size);
		else
			new_total[0] = '\0';
		free(*total);
		*total = new_total;
	}

	strlcat(*total, line, *total_size);
}

int main(int argc, char **argv) {
	char line[BUFSIZE];
	uint result = 0;
	char *total = NULL;
	uint total_size = 0;

	FILE *file = fopen(argv[1], "r");

	while(fgets(line, BUFSIZE, file)) {
		remove_newline(line);
		result += calculate_instructions(line);
		add_to_total(&total, &total_size, line);
	}

	printf("Part 1: %u\n", result);
	printf("Part 2: %u\n", calculate_instructions(total));

	free(total);
	fclose(file);
	return 0;
}