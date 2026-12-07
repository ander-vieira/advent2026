#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef unsigned char uchar;
typedef unsigned int uint;

#define BUFSIZE 256
#define NUMS_STEP 16
#define NUM_OPS 3

typedef uint (*op_fun)(uint, uint*);

typedef struct s_op {
	op_fun fun;
	uint params[2];
} t_op;

typedef struct s_nums {
	uint *values;
	uint len;
	uint capacity;
} t_nums;

uint op_append(uint value, uint *params) {
	return value * 10 + params[0];
}

uint op_mult(uint value, uint *params) {
	return value * params[0];
}

uint op_div(uint value, uint *params) {
	return value / params[0];
}

uint op_rep(uint value, uint *params) {
	uint result = 0;
	uint place = 1;

	//Hardcoded behavior for 0: [0->8] returns 8 instead of 0
	if(value == 0 && params[0] == 0)
		return params[1];

	while(value != 0) {
		uint digit = ((value % 10) == params[0]) ? params[1] : (value % 10);

		result += digit * place;
		value /= 10;
		place *= 10;
	}

	return result;
}

uint op_oct(uint value, uint *params) {
	uint result = 0;
	uint place = 1;

	while(value != 0) {
		result += (value % 8) * place;
		value /= 8;
		place *= 10;
	}

	return result;
}

uint op_bksp(uint value, uint *params) {
	return value / 10;
}

//Count number of ops in line
uint count_ops(char *line) {
	uint len = strlen(line);
	uint count;
	uchar in;

	for(uint i = 0 ; i < len ; i++) {
		if(line[i] == '[') {
			if(in) fprintf(stderr, "SANITY CHECK: badly formatted input\n");
			count++;
			in = 1;
		} else if(line[i] == ']') {
			if(!in) fprintf(stderr, "SANITY CHECK: badly formatted input\n");
			in = 0;
		}
	}

	return count;
}

uint parse_op(t_op *op, char *line) {
	uint op_len = 0;

	if(sscanf(line, "[%u]%n", op->params, &op_len) == 1 && op_len != 0)
		op->fun = op_append;
	else if(sscanf(line, "[*%u]%n", op->params, &op_len) == 1 && op_len != 0)
		op->fun = op_mult;
	else if(sscanf(line, "[/%u]%n", op->params, &op_len) == 1 && op_len != 0)
		op->fun = op_div;
	else if(sscanf(line, "[%u->%u]%n", op->params, op->params + 1, &op_len) == 2 && op_len != 0)
		op->fun = op_rep;
	else if(sscanf(line, "[oct]%n", &op_len) == 0 && op_len != 0)
		op->fun = op_oct;
	else if(sscanf(line, "[bksp]%n", &op_len) == 0 && op_len != 0)
		op->fun = op_bksp;
	else
		fprintf(stderr, "SANITY CHECK: badly formatted input\n");

	return op_len;
}

void parse_ops(t_op *ops, uint ops_count, char *line) {
	for(int i = 0 ; i < ops_count ; i++)
		line += parse_op(ops + i, line) + 1;
}

void add_number(t_nums *nums, uint num) {
	//Don't insert duplicate numbers
	for(uint i = 0 ; i < nums->len ; i++)
		if(nums->values[i] == num)
			return;

	//If buffer at capacity, allocate bigger one and copy values
	if(nums->len == nums->capacity) {
		nums->capacity += NUMS_STEP;
		uint *new_values = calloc(nums->capacity, sizeof(uint));
		for(uint i = 0 ; i < nums->len ; i++)
			new_values[i] = nums->values[i];
		free(nums->values);
		nums->values = new_values;
	}

	//Append new value to buffer
	nums->values[nums->len] = num;
	nums->len += 1;
}

uint count_numbers_1(t_op *ops, uint ops_count) {
	t_nums nums = {NULL, 0, 0};

	add_number(&nums, 0);
	for(uint k = 0 ; k < NUM_OPS ; k++) {
		uint len = nums.len;//MUST extract the value so the newly added values aren't immediately checked
		for(uint i = 0 ; i < len ; i++)
			for(uint j = 0 ; j < ops_count ; j++)
				add_number(&nums, ops[j].fun(nums.values[i], ops[j].params));
	}
	
	uint result = 0;
	for(uint i = 0 ; i < nums.len ; i++)
		result += nums.values[i];
	
	free(nums.values);
	return result;
}

uint count_numbers_2(t_op *ops, uint ops_count) {
	t_nums nums = {NULL, 0, 0};

	add_number(&nums, 0);
	//DO NOT extract the len so the newly added values ARE immediately checked without needing another loop
	for(uint i = 0 ; i < nums.len ; i++)
		for(uint j = 0 ; j < ops_count ; j++) {
			uint value = ops[j].fun(nums.values[i], ops[j].params);
			//Part 2: operations that would result in more than four digits do nothing
			//If the op does nothing, the number remains the same, so duplicate checking will discard it
			//This also ensures the loop terminates without a limit on the instruction number
			if(value < 10000)
				add_number(&nums, value);
		}
	
	uint result = 0;
	for(uint i = 0 ; i < nums.len ; i++)
		result += nums.values[i];
	
	free(nums.values);
	return result;
}

int main(int argc, char **argv) {
	char line[BUFSIZE];
	uint ops_count;
	t_op *ops;

	FILE *file = fopen(argv[1], "r");

	//Input is a single line :)
	fgets(line, BUFSIZE, file);

	ops_count = count_ops(line);
	ops = calloc(ops_count, sizeof(t_op));
	parse_ops(ops, ops_count, line);

	printf("Part 1: %u\n", count_numbers_1(ops, ops_count));
	printf("Part 2: %u\n", count_numbers_2(ops, ops_count));

	free(ops);
	fclose(file);
	return 0;
}
