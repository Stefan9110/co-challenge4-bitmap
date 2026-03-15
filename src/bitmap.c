#include "bitmap.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

bool get_bmp(const bitmap_t *map, size_t index)
{
	assert(index < map->size); 
	size_t byte_index = index / MAP_BLOCK_SIZE;
	size_t bit_index = index % MAP_BLOCK_SIZE;

	// ULL (casting to unsigned) is required for mitigating the sign extension
	map_block_t mask = 1ULL << bit_index;

	// And the bits with 0000...1...0000 to obtain
	// the bit at position bit_index
	return (map->data[byte_index] & mask) != 0;
}

size_t get_required_bytes(size_t bitmap_size)
{
	return (((int64_t)bitmap_size - 1) / MAP_BLOCK_SIZE + 1) *
	       sizeof(map_block_t);
}

int init_bitmap(bitmap_t *map, size_t size)
{
	size_t allocated_bytes = get_required_bytes(size);
	void *buf = malloc(allocated_bytes);
	if (buf == NULL)
		return -1;

	map->size = size;
	map->data = memset(buf, 0x00, allocated_bytes);
	return 0;
}

void free_bitmap(bitmap_t *map)
{
	if (map->data != NULL)
		free(map->data);
	memset(map, 0, sizeof(bitmap_t));
}

static void print_bits(uint8_t byte)
{
	for (int i = 0; i < 8; i++)
		printf("%d", (byte >> i) & 1);
}

void dump_bmp(const bitmap_t *map)
{
	size_t num_blocks = get_required_bytes(map->size) / sizeof(map_block_t);
	for (size_t i = 0; i < num_blocks; i++) {
		printf("Block %zu:\n\t", i);

		// In little endian, the MSB is at the highest address,
		// so we print the bytes in reverse order
		for (int64_t j = 0; j < sizeof(map_block_t); j++) {
			uint8_t byte = (map->data[i] >> (j * 8)) & 0xFF;

			print_bits(byte);
			printf(" ");
			if (j == 3)
				printf("\n\t");
		}
		printf("\n");
	}
}
