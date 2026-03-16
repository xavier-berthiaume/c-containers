#include <dynamic_array.h>

#include <glib.h>
#include <stdlib.h>

#define INITIAL_SIZE 1
#define RESIZE_FACTOR 2

#define G_LOG_DOMAIN "C-Containers::DynamicArray"

/*
 * Internally DynamicArray is a continuous block of memory that contains a
 * continuous sequence of pointers to some abstract item
 *
 * The main assumption that can be made about how this object structures data:
 * - The memory is allocated in continuous blocks
 * - The last element of the allocated space is always a NULL pointer except
 * when the array is full
 * - The last existing pointer in the list is always followed by a NULL pointer
 * except when the array is full
 *
 */
struct DynamicArray {
  void (*data_destructor)(
      void *); // Pointer to a function that should be called
               // when an element needs to be destroyed
  void **data;
  int32_t current_size;
  int32_t allocated_size; // Starts with INITIAL_SIZE
};

/**
 * @brief Resizes the passed DynamicArray object to have double the capacity
 *
 * @param da DynamicArray to resize. The initial pointer is replaced by a new
 * pointer, so it's important to capture the new pointer.
 *
 * @note Internally handles the destruction of the old DynamicArray object
 * @note NULL safe (returns initial parameter)
 *
 * @see RESIZE_FACTOR
 */
static void resize(DynamicArray *da) {
  g_debug("Resizing dynamic array");

  if (!da) {
    return;
  }

  // Create the new array and initialize it
  int32_t newcount = da->allocated_size * RESIZE_FACTOR;
  int32_t newsize = newcount * sizeof(void *);
  void **newarr = malloc(newsize);

  for (int i = 0; i < newcount; i++) {
    if (i < da->current_size) {
      newarr[i] = da->data[i];
      continue;
    }
    newarr[i] = NULL;
  }

  free(da->data);
  da->data = newarr;
  da->allocated_size = newcount;
}

/**
 * @brief Helper function that specifically removes an element at a position
 * without touching any other data
 */
static void da_removeatposition(DynamicArray *array, int32_t position) {
  g_debug("Removing dynamic array element at position: %d", position);
  if (position > array->current_size) {
    return;
  }

  // Call the destructor function if one is associated
  if (array->data_destructor) {
    g_debug("Calling assigned data destructor");
    array->data_destructor(array->data[position]);
  }
  free(array->data[position]);
  array->data[position] = NULL;
}

DynamicArray *da_create(void) {
  DynamicArray *da = malloc(sizeof(DynamicArray));
  if (!da) {
    return NULL;
  }

  int32_t ar_size = sizeof(void *) * INITIAL_SIZE;
  g_debug("Creating dynamic array with size: %d", ar_size);
  da->data = malloc(ar_size);

  if (!da->data) {
    return NULL;
  }

  g_debug("Successfully allocated memory, setting all elements to NULL and "
          "initializing variables");

  for (int i = 0; i < INITIAL_SIZE; i++) {
    da->data[i] = NULL;
  }
  da->current_size = 0;
  da->allocated_size = INITIAL_SIZE;
  da->data_destructor = NULL;

  return da;
}

void da_destroy(DynamicArray *da) {
  g_debug("Destroying dynamic array");
  if (!da) {
    return;
  }

  for (int i = 0; i < da->current_size; i++) {
    da_removeatposition(da, i);
  }

  free(da->data);
  free(da);
}

int32_t da_getsize(const DynamicArray *da) {
  if (!da) {
    return -1;
  }

  return da->current_size;
}

int32_t da_getmemorysize(const DynamicArray *da) {
  if (!da) {
    return -1;
  }

  return da->allocated_size;
}

void da_add_int(DynamicArray *array, int32_t value) {
  da_add_int32_t(array, value);
}

void da_add_int64_t(DynamicArray *array, int64_t value) {
  int64_t *ptr = malloc(sizeof(int64_t));
  *ptr = value;

  da_add_data(array, ptr);
}

void da_add_int32_t(DynamicArray *array, int32_t value) {
  int32_t *ptr = malloc(sizeof(int32_t));
  *ptr = value;

  da_add_data(array, ptr);
}

void da_add_int16_t(DynamicArray *array, int16_t value) {
  int16_t *ptr = malloc(sizeof(int16_t));
  *ptr = value;

  da_add_data(array, ptr);
}

void da_add_uint(DynamicArray *array, uint32_t value) {
  da_add_uint32_t(array, value);
}

void da_add_uint64_t(DynamicArray *array, uint64_t value) {
  uint64_t *ptr = malloc(sizeof(uint64_t));
  *ptr = value;

  da_add_data(array, ptr);
}

void da_add_uint32_t(DynamicArray *array, uint32_t value) {
  uint32_t *ptr = malloc(sizeof(uint32_t));
  *ptr = value;

  da_add_data(array, ptr);
}

void da_add_uint16_t(DynamicArray *array, uint16_t value) {
  uint16_t *ptr = malloc(sizeof(uint16_t));
  *ptr = value;

  da_add_data(array, ptr);
}

void da_add_char(DynamicArray *array, char c) {
  char *ptr = malloc(sizeof(char));
  *ptr = c;

  da_add_data(array, ptr);
}

void da_add_data(DynamicArray *array, void *element) {
  g_debug("Adding data to dynamic array");
  if (array->current_size + 1 > array->allocated_size) {
    resize(array);
  }

  g_debug("Adding data pointer at array end");
  array->data[array->current_size++] = element;
}

void da_remove_at(DynamicArray *array, int32_t position) {
  da_removeatposition(array, position);

  if (position == array->allocated_size - 1) {
    return; // Deleted the last element, no need to slide any data down
  }

  // Slide down the data starting at position to keep pointers contiguous
  while (position++ < array->allocated_size) {
    array[position - 1] = array[position];

    if (array->data[position] == NULL) {
      break;
    }
  }
}

void *da_get_at(DynamicArray *array, int32_t position) {
  if (position < 0 || position >= array->current_size) {
    return NULL;
  }

  return array->data[position];
}
