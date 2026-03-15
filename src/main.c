#include "bitmap.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int main(void)
{
	bitmap_t map;
	// Initialize the bitmap with 64 bits of available space
	// This will allocate one (1) map_block_t of space
	init_bitmap(&map, 64);

	// Set the 0th, 1st, and 63rd bits
	set_bmp(&map, 0, false);
	set_bmp(&map, 1, true);
	set_bmp(&map, 63, true);

	// Check the values of the 0th, 1st, and 63rd bits
	bool bit_0 = get_bmp(&map, 0);
	bool bit_1 = get_bmp(&map, 1);
	bool bit_63 = get_bmp(&map, 63);

	// Print the results
	printf("Bit 0: %d\n", bit_0); // Expected to be 0 (false)
	printf("Bit 1: %d\n", bit_1); // Expected to be 1 (true)
	printf("Bit 63: %d\n", bit_63); // Expected to be 1 (true)

	// Dump the bitmap to see the internal state
	dump_bmp(&map);

	// Free the allocated memory for the bitmap
	free_bitmap(&map);
	return EXIT_SUCCESS;
}
