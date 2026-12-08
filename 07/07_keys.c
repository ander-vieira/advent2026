#include "07.h"

uint keys_add(t_keys *keys, char *buf) {
	//If the key exists, return its existing index
	for(uint i = 0 ; i < keys->len ; i++)
		if(!strcmp(keys->arr[i], buf))
			return i;
	
	//If buffer at capacity, reallocate
	if(keys->len == keys->capacity) {
		keys->capacity += BUFSTEP;
		char **new_arr = calloc(keys->capacity, sizeof(char *));

		for(uint i = 0 ; i < keys->len ; i++)
			new_arr[i] = keys->arr[i];

		free(keys->arr);
		keys->arr = new_arr;
	}
		
	keys->arr[keys->len] = strdup(buf);
	return (keys->len)++;
}

uint keys_find(t_keys *keys, char *value) {
	for(uint i = 0 ; i < keys->len ; i++)
		if(!strcmp(keys->arr[i], value))
			return i;

	return KEY_NONE;
}

void keys_free(t_keys *keys) {
	for(uint i = 0 ; i < keys->len ; i++)
		free(keys->arr[i]);
	free(keys->arr);
	*keys = (t_keys){NULL, 0, 0};
}
