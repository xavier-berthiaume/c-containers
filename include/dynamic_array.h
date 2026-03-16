/**
 * @file dynamic_array.h
 * @brief My implementation of a dynamic array
 * @author Xavier Berthiaume
 * @date 11 mars 2026
 */
#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stdint.h>

/**
 * @brief The struct declaration for the DynamicArray object
 *
 * This struct should be treated as a black box.
 *
 * @note Fields should not be accessed directly; use the accessor/mutator da_*
 * functions
 */
typedef struct DynamicArray DynamicArray;

/**
 * @brief Struct factory
 *
 * @param data_ptr_size Size of the stored objects pointer size. Watch out, its
 * a size16_t
 *
 * @returns The created DynamicArray object
 */
DynamicArray *da_create(void);

/**
 * @brief Struct destructor
 *
 * @param da Pointer to the DynamicArray to destroy
 */
void da_destroy(DynamicArray *da);

/**
 * @brief Returns the number of non-NULL pointers in the array *
 *
 * @note NULL safe (returns a -1 on null access)
 */
int32_t da_getsize(const DynamicArray *da);

/**
 * @brief Returns the full size in memory the object is taking up
 *
 * @note NULL safe (returns a -1 on null access)
 */
int32_t da_getmemorysize(const DynamicArray *da);

/**
 * @brief Shorthand method to add a signed integer
 *
 * @see da_add_int32_t()
 */
void da_add_int(DynamicArray *array, int32_t value);

/**
 * @brief Adds a signed 64 bit integer to the list
 *
 * Internally, memory is allocated for a pointer to the integer that's stored,
 * and it's that pointer that's stored
 *
 * @note Not NULL safe
 * @see da_add_data()
 */
void da_add_int64_t(DynamicArray *array, int64_t value);

/**
 * @brief Adds a signed 32 bit integer to the list
 *
 * Internally, memory is allocated for a pointer to the integer that's stored,
 * and it's that pointer that's stored
 *
 * @note Not NULL safe
 * @see da_add_data()
 */
void da_add_int32_t(DynamicArray *array, int32_t value);

/**
 * @brief Adds a signed 16 bit integer to the list
 *
 * Internally, memory is allocated for a pointer to the integer that's stored,
 * and it's that pointer that's stored
 *
 * @note Not NULL safe
 * @see da_add_data()
 */
void da_add_int16_t(DynamicArray *array, int16_t value);

/**
 * @brief Shorthand method to add an unsigned integer
 *
 * @see da_add_uint32_t()
 */
void da_add_uint(DynamicArray *array, uint32_t value);

/**
 * @brief Adds an unsigned 64 bit integer to the list
 *
 * Internally, memory is allocated for a pointer to the integer that's stored,
 * and it's that pointer that's stored
 *
 * @note Not NULL safe
 * @see da_add_data()
 */
void da_add_uint64_t(DynamicArray *array, uint64_t value);

/**
 * @brief Adds an unsigned 32 bit integer to the list
 *
 * Internally, memory is allocated for a pointer to the integer that's stored,
 * and it's that pointer that's stored
 *
 * @note Not NULL safe
 * @see da_add_data()
 */
void da_add_uint32_t(DynamicArray *array, uint32_t value);

/**
 * @brief Adds an unsigned 16 bit integer to the list
 *
 * Internally, memory is allocated for a pointer to the integer that's stored,
 * and it's that pointer that's stored
 *
 * @note Not NULL safe
 * @see da_add_data()
 */
void da_add_uint16_t(DynamicArray *array, uint16_t value);

/**
 * @brief Adds a char to the list
 *
 * Internally, memory is allocated for a pointer to the char that's stored,
 * and it's that pointer that's stored
 *
 * @note Not NULL safe
 * @see da_add_data()
 */
void da_add_char(DynamicArray *array, char c);

/**
 * @brief Adds a generic pointer at the end of the contiguous list of pointers
 *
 * @warning Not NULL safe
 */
void da_add_data(DynamicArray *array, void *data);

/**
 * @brief Removes the pointer at the position in the list of contiguous pointers
 *
 * If there's no data (NULL) at the position, nothing is done
 */
void da_remove_at(DynamicArray *array, int32_t position);

/**
 * @brief Gets the pointer at the given position.
 *
 * @note It is up to the caller to cast and dereference the pointer into usable
 * data.
 */
void *da_get_at(DynamicArray *array, int32_t position);

#endif
