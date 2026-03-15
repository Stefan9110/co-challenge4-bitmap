#ifndef BITMAP_H
#define BITMAP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef uint64_t map_block_t; // A block of 64 bits
#define MAP_BLOCK_SIZE \
	(8 * sizeof(map_block_t)) // Number of bits in a map_block_t

/**
 * Bitmap structure that holds an array of map_block_t and its size.
 * - data: Pointer to an array of map_block_t that represents the bitmap. Each map_block_t can hold MAP_BLOCK_SIZE bits.
 * - size: The total number of bits that the bitmap can represent. This is not the number of map_block_t elements, but the total number of bits that can be indexed in the bitmap.
 *
 * @see get_required_bytes() for calculating the number of bytes needed to store a bitmap of a given size.
 */
typedef struct {
	map_block_t *data;
	size_t size;
} bitmap_t;

/**
 * Sets the bit at the specified index to the given value (true for 1, false for 0).
 * Determines the map_block_t index and the bit position within that block for the specified index.
 *   - map_block_index = index / MAP_BLOCK_SIZE
 *   - bit_position = index % MAP_BLOCK_SIZE
 * Updates the corresponding bit in the map_block_t at map_block_index to the specified value.
 *
 * If index is out of bounds (greater than or equal to the size of the bitmap), the function grows the map->data array to accommodate the new index, initializing new blocks to 0. The size of the bitmap is updated accordingly.
 *
 * @param map Pointer to the bitmap structure.
 * @param index The index of the bit to set.
 * @param value The value to set the bit to (true for 1, false for 0).
 * @return 0 on success, -1 if memory allocation fails when growing the bitmap.
 */
int set_bmp(bitmap_t *map, size_t index, bool value);

/**
 * Retrieves the value of the bit at the specified index.
 * Assumes that the index is within the bounds of the bitmap size. 
 * @param map Pointer to the bitmap structure.
 * @param index The index of the bit to retrieve.
 * @return true if the bit is set (1), false if it is not set (0). 
 */
bool get_bmp(const bitmap_t *map, size_t index);

/**
 * Initializes a bitmap structure with the specified size (number of bits).
 * Allocates memory for the data array based on the required number of bytes to store the specified number of bits.
 * Initializes all bits in the bitmap to 0 (false).
 *
 * @param map Pointer to the bitmap structure to initialize.
 * @param size The total number of bits that the bitmap should be able to represent.
 * @return 0 on success, -1 if memory allocation fails.
 */
int init_bitmap(bitmap_t *map, size_t size);

/**
 * Frees the memory allocated for the bitmap's data array and resets the bitmap structure.
 * @param map Pointer to the bitmap structure to free.
 */
void free_bitmap(bitmap_t *map);

/**
 * Calculates the number of bytes required to store a bitmap of the specified size (number of bits).
 * The calculation is based on the number of map_block_t elements needed to represent the specified number of bits, multiplied by the size of map_block_t.
 *
 * @param bitmap_size The total number of bits that the bitmap should be able to represent.
 * @return The number of bytes required to store a bitmap of the specified size.
 */
size_t get_required_bytes(size_t bitmap_size);

/**
 * Prints the bits of the given bitmap in a human-readable format for debugging purposes. 
 * Each map_block_t is printed as a sequence of bits, where the topmost and leftmost bit corresponds to the least significant bit of the map_block_t, and the bottommost and rightmost bit corresponds to the most significant bit. The output is organized by blocks, with each block's bits printed on a separate line.
 * @param map Pointer to the bitmap structure to dump.
 */
void dump_bmp(const bitmap_t *map);

#endif // BITMAP_H
