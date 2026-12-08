#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;

typedef struct s_input {
	char seed[16];//Assume input is bounded for simpler memory management :)
	ulong start;
	ulong length;
} t_input;

typedef struct s_state {
	ulong str_len;
	ulong i;
	ulong pos;
} t_state;

#define BUFSIZE 256

//Read the three lines of the input, assume formatting is correct
static t_input parse_input(char *filename) {
	t_input input = {"", 0, 0};
	FILE *file = fopen(filename, "r");
	char buf[BUFSIZE];

	fgets(buf, BUFSIZE, file);
	if(sscanf(buf, "Seed: %s\n", input.seed) != 1)
		fprintf(stderr, "Error when parsing seed\n");
	fgets(buf, BUFSIZE, file);
	if(sscanf(buf, "Password start: %lu\n", &input.start) != 1)
		fprintf(stderr, "Error when parsing start\n");
	fgets(buf, BUFSIZE, file);
	if(sscanf(buf, "Password length: %lu\n", &input.length) != 1)
		fprintf(stderr, "Error when parsing length\n");

	fclose(file);
	return input;
}

//Brute force approach: build progressively bigger strings from the previous ones,
//then cut out the part of the string you want.
//Smart approach since the brute force approach breaks in part 2:
//Calculate the process in reverse: where did this character in the long string come from in the seed?
//For each position from start to start + length - 1:
//1. Calculate how many times the string must be extended before it includes the position
//2. Based on the position's place in the i-times extended string,
//   calculate its position in the (i-1)-times extended string.
//   - If the position is before str_len - i (the size of the (i-1)-times extended string),
//     then its position in that string will be (i - 1 + (str_len - pos - 1)):
//     e.g. str_len = 14, i = 3, pos = 11
//     for i = 2 its new position will be (3 + 14 - 11 - 2) = 4
//   - Otherwise, the position is unchanged from that string to the current one.
//3. Repeat this process until you get its place in the 0-times extended string (the seed).
//4. That character of the password is the same as the found character of the seed.

//Get the position on the seed for a character on the big string
static ulong get_seed_position(ulong pos, ulong seed_len) {
	t_state state = {seed_len, 0, pos};

	//Build out the string until its length includes the position
	while(state.str_len <= state.pos) {
		state.i += 1;
		state.str_len += state.i;
	}

	//Update the position to what it must have been in previous iterations
	while(state.i > 0) {
		//Position was created in this iteration: update to the position the character is copied from
		if(state.pos >= state.str_len - state.i)
			state.pos = state.i + state.str_len - state.pos - 2;
		state.str_len -= state.i;
		state.i -= 1;
	}

	//Sanity check: final string after retracting must match seed
	if(seed_len != state.str_len)
		fprintf(stderr, "ERROR retracted string length %lu does not match seed length %lu\n", state.str_len, seed_len);

	return state.pos;
}

//Allocate memory since password length is known, then get each character's seed position and copy
//Input start is offset by 1 because of 0-indexing vs 1-indexing
static char *generate_password(t_input input) {
	ulong seed_len = strlen(input.seed);
	char *password = calloc(input.length + 1, sizeof(char));

	for(uint pos = 0 ; pos < input.length ; pos++)
		password[pos] = input.seed[get_seed_position(input.start + pos - 1, seed_len)];
	password[input.length] = '\0';

	return password;
}

int main(int argc, char **argv) {
	t_input input = parse_input(argv[1]);

	//Validate the input
	printf("Seed %s, start %lu, length %lu\n", input.seed, input.start, input.length);

	//Part 1
	char *password1 = generate_password(input);
	printf("Part 1 password: %s\n", password1);
	free(password1);

	//Part 2
	input.start += 100000000000000;
	char *password2 = generate_password(input);
	printf("Part 2 password: %s\n", password2);
	free(password2);

	return 0;
}
