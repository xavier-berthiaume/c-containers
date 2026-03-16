#include <assert.h>
#include <stdlib.h>

#include <dynamic_array.h>

int main(void) {
  // Test int32_t storage
  DynamicArray *a = da_create();
  assert(da_getsize(a) == 0);

  da_add_int32_t(a, 25);
  assert(da_getsize(a) == 1);

  da_add_int32_t(a, 30);
  assert(da_getsize(a) == 2);

  da_add_int32_t(a, 28);
  assert(da_getsize(a) == 3);

  da_add_int32_t(a, 10);
  assert(da_getsize(a) == 4);

  assert(*(int32_t *)da_get_at(a, 0) == 25);
  assert(*(int32_t *)da_get_at(a, 1) == 30);
  assert(*(int32_t *)da_get_at(a, 2) == 28);

  da_destroy(a);

  // Test int64_t storage
  DynamicArray *b = da_create();
  assert(da_getsize(b) == 0);

  da_add_int64_t(b, 25);
  assert(da_getsize(b) == 1);

  da_add_int64_t(b, 30);
  assert(da_getsize(b) == 2);

  da_add_int64_t(b, 28);
  assert(da_getsize(b) == 3);

  da_add_int64_t(b, 10);
  assert(da_getsize(b) == 4);

  assert(*(int64_t *)da_get_at(b, 0) == 25);
  assert(*(int64_t *)da_get_at(b, 1) == 30);
  assert(*(int64_t *)da_get_at(b, 2) == 28);

  da_destroy(b);

  // Test int16_t storage
  DynamicArray *c = da_create();
  assert(da_getsize(c) == 0);

  da_add_int16_t(c, 25);
  assert(da_getsize(c) == 1);

  da_add_int16_t(c, 30);
  assert(da_getsize(c) == 2);

  da_add_int16_t(c, 28);
  assert(da_getsize(c) == 3);

  da_add_int16_t(c, 10);
  assert(da_getsize(c) == 4);

  assert(*(int16_t *)da_get_at(c, 0) == 25);
  assert(*(int16_t *)da_get_at(c, 1) == 30);
  assert(*(int16_t *)da_get_at(c, 2) == 28);

  da_destroy(c);

  return 0;
}
