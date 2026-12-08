#include "07.h"

static unsigned char parse_line(t_keys *keys, t_line *line, char *buf) {
	char buf1[10], buf2[10], buf3[10];
	uint x, y;

	if(sscanf(buf, "%s is at %u,%u\n", buf1, &x, &y) == 3) {
		*line = (t_line){
			.type = TYPE_AT,
			.key = keys_add(keys, buf1),
			.at = {
				.x = x,
				.y = y
			}
		};
		return 1;
	} else if(sscanf(buf, "%s is %d,%d from %s\n", buf1, &x, &y, buf2) == 4) {
		*line = (t_line){
			.type = TYPE_FROM,
			.key = keys_add(keys, buf1),
			.from = {
				.x = x,
				.y = y,
				.key = keys_add(keys, buf2)
			}
		};
		return 1;
	} else if(sscanf(buf, "%s is between %s and %s\n", buf1, buf2, buf3) == 3) {
		*line = (t_line){
			.type = TYPE_BETWEEN,
			.key = keys_add(keys, buf1),
			.between = {
				.key1 = keys_add(keys, buf2),
				.key2 = keys_add(keys, buf3)
			}
		};
		return 1;
	} else {
		fprintf(stderr, "ERROR: bad formatting on line: \"%s\"\n", buf);
		return 0;
	}
}

t_data parse_data(FILE *file) {
	t_data data = {{NULL, 0, 0}, {NULL, 0, 0}};
	char buf[BUFSIZE];

	while(fgets(buf, BUFSIZE, file)) {
		t_line line;

		if(parse_line(&data.keys, &line, buf))
			lines_add(&data.lines, line);
	}

	return data;
}
