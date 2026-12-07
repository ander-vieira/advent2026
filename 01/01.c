#include <stdlib.h>
#include <stdio.h>

typedef unsigned int uint;

#define BUFSIZE 128
#define INPUT_S 1000
#define OUTPUT_S 3

int main(int argc, char **argv) {
	uint number;
	uint count[INPUT_S];
	uint max[OUTPUT_S], maxcount[OUTPUT_S], min[OUTPUT_S], mincount[OUTPUT_S];
	char line[BUFSIZE];

	//Open file (skip safety checks for agility)
	FILE *file = fopen(argv[1], "r");

	//Initialize
	for(uint i = 0 ; i < INPUT_S ; i++)
		count[i] = 0;
	for(uint j = 0 ; j < OUTPUT_S ; j++) {
		max[j] = 0;
		maxcount[j] = 0;
		min[j] = 0;
		mincount[j] = 0;
	}

	//Read file line by line
	while(fgets(line, BUFSIZE, file)) {
		//Convert each line to number, increase count for that number
		number = atoi(line);
		count[number]++;
	}

	//Keep track of 3 largest and 3 smallest counts
	for(uint i = 0 ; i < INPUT_S ; i++) {
		for(uint j = 0 ; j < OUTPUT_S ; j++) {
			//If larger than current 3 largest
			if(maxcount[j] < count[i]) {
				//Move any of 3 largest that are smaller down
				for(uint k = OUTPUT_S - 1 ; k > j ; k--) {
					max[k] = max[k - 1];
					maxcount[k] = maxcount[k - 1];
				}

				//Slot in new 3 largest
				max[j] = i;
				maxcount[j] = count[i];

				//Assume it can't be in 3 largest AND 3 smallest at the same time
				break;
			}

			//If smaller than current 3 smallest
			if(count[i] > 0 && (mincount[j] == 0 || mincount[j] > count[i])) {
				//Move any of 3 smallest that are larger down
				for(uint k = OUTPUT_S - 1 ; k > j ; k--) {
					min[k] = min[k - 1];
					mincount[k] = mincount[k - 1];
				}

				//Slot in new 3 smallest
				min[j] = i;
				mincount[j] = count[i];

				break;
			}
		}
	}

	printf("Result of part 1 %u\n", max[0] * max[1] * max[2]);
	printf("Result of part 2 %u\n", min[0] * min[1] * min[2]);

	fclose(file);
	return 0;
}
