#include "../common.c"
#include "../lex.c"
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct {
	U64 key;
	U64 value;
} Count;

void part_one(Count *ids) {
	Count max0 = {0};
	Count max1 = {0};
	Count max2 = {0};
	for (int i=0; i<hmlen(ids); ++i) {
		Count c = ids[i];
		if (c.value > max0.value) {
			max2 = max1;
			max1 = max0;
			max0 = c;
		} else if (c.value > max1.value) {
			max2 = max1;
			max1 = c;
		} else if (c.value > max2.value) {
			max2 = c;
		}
	}

	printf("part one: %llu\n", max0.key * max1.key * max2.key);

}

void part_two(Count *ids) {
	Count min0 = {0, INT_MAX};
	Count min1 = {0, INT_MAX};
	Count min2 = {0, INT_MAX};
	for (int i=0; i<hmlen(ids); ++i) {
		Count c = ids[i];
		if (c.value < min0.value) {
			min2 = min1;
			min1 = min0;
			min0 = c;
		} else if (c.value < min1.value) {
			min2 = min1;
			min1 = c;
		} else if (c.value < min2.value) {
			min2 = c;
		}
	}

	printf("part two: %llu\n", min0.key * min1.key * min2.key);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Must supply filepath to puzzle input\n");
        exit(1);
    }

	char *file_name = argv[1];
	
	char *file_data;
	U64 file_size;
	if (!read_entire_file(file_name, &file_data, &file_size)) {
		fatal("failed to read file %s", file_name);
	}

	init_lexer(file_name, file_data);
	Count *ids = {0};

	while (!is_token(TOKEN_EOF)) {
		U64 id = parse_int();
		U64 count = hmget(ids, id) + 1;
		hmput(ids, id, count);
		match_token('\n');
		match_token('\r');
	}

	part_one(ids);
	part_two(ids);

    return 0;
}
