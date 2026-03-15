#ifdef MACOS
    .global _set_bmp
    malloc: jmp _malloc
    calloc: jmp _calloc
    realloc: jmp _realloc
    memset: jmp _memset
#else
    .global set_bmp
    _malloc: jmp malloc
    _calloc: jmp calloc
    _realloc: jmp realloc
    _memset: jmp memset
#endif

.text
.equ MAP_BLOCK_SIZE, 0x40

# TODO: Implement set_bmp according to the assignment description.
# It should set the bit at the specified index to the given value (true or false).
# If the index is out of bounds, set_bmp should use the helper extend_bitmap to increase the size of the bitmap until it can accommodate the specified index.
# The function should return 0 on success and -1 on failure (e.g., if memory allocation fails).
# NOTE: The bitmap_t structure is defined in include/bitmap.h and contains a pointer to the bitmap data and the size of the bitmap in bits.
# You will need to manipulate the bitmap data to set or clear the appropriate bit based on the index and value provided.
# Hint: extend_bitmap should grow the map->data arrray using multiplicative increase strategy, with a growth factor of 2.

# int set_bmp(bitmap_t *map, size_t index, bool value);
_set_bmp:
set_bmp:
    ret

# int extend_bitmap(bitmap_t *map)
_extend_bitmap:
extend_bitmap:
    ret
