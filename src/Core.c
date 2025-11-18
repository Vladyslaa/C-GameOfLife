#include "../include/Core.h"

#include <string.h>

const int mapDirections[8][2] = {
	{ -1, -1 },
	{ -1,  0 },
	{ -1,  1 },
	{  0, -1 },
	{  0,  1 },
	{  1, -1 },
	{  1,  0 },
	{  1,  1 }
};

void update() {
	for (size_t y = 0; y < size_y; ++y) {
		for (size_t x = 0; x < size_x; ++x) {
			const size_t index = y * size_x + x;
			uint8_t neighbours = 0;

			for (size_t i = 0; i < 8; ++i) {
				const size_t nx = x + mapDirections[i][0];
				const size_t ny = y + mapDirections[i][1];

				if (nx >= size_x || ny >= size_y) continue;

				if (map[ny * size_x + nx] != 0) ++neighbours;
			}

			if (neighbours < 2 || neighbours > 3) {
				map_new[index] = 0;
			} else if(neighbours == 2) {
				map_new[index] = map[index];
			} else {
				map_new[index] = 1;
			}
		}
	}

	const uint8_t* temp = map_new;
	map_new = map;
	map = temp;
}

void init(const size_t width, const size_t height) {
	srand((unsigned)time(NULL));

	size_x = width;
	size_y = height;

	map = malloc(width * height * sizeof(uint8_t));
	map_new = malloc(width * height * sizeof(uint8_t));

	if (!map || !map_new) {
		fprintf(stderr, "Error: Out of memory\n");
		exit(1);
	}

	generate_random();
}

void place_cell(const size_t x, const size_t y) {
	if (x >= size_x || y >= size_y) return;
	map[y * size_x + x] = 1;
}

void remove_cell(const size_t x, const size_t y) {
	if (x >= size_x || y >= size_y) return;
	map[y * size_x + x] = 0;
}

void generate_random() {
	for (size_t x = 0; x < size_x; ++x) {
		for (size_t y = 0; y < size_y; ++y) {
			map[y * size_x + x] = rand() % 2;
		}
	}
}

void clear() {
	memset(map, 0, size_x * size_y * sizeof(uint8_t));
}