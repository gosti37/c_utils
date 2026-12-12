#include "c_utils_darr.h"
#include <stdio.h>

#define PRINT_DARR_INT(a)                                               \
  do {                                                                  \
    for (size_t i = 0; i < darr_size((a)); i++) {                       \
      printf("%d\n", darr_at((a), i));                                  \
    }                                                                   \
  } while (0)

typedef struct{
  float x, y;
} vec2;

int main(void) {
  typedef darr(int) int_arr;
  typedef darr(vec2) vec2_arr;

  int_arr a = {0};

  darr_new(a, 10);

  printf("Pushing back values 5 to 1 and printing them:\n");

  for (size_t i = 5; i > 0; i--)
    darr_push_back(a, i);

  PRINT_DARR_INT(a);

  printf("Printing size of dynamic array: %zu\n", darr_size(a));
  printf("Printing capacity of dynamic array: %zu\n", darr_cap(a));

  darr_resize(a, 3);
  printf("Printing size of dynamic array after resizing: %zu\n", darr_size(a));
  printf("Printing capacity of dynamic array after resizing: %zu\n", darr_cap(a));

  printf("Printing values after resizing:\n");

  PRINT_DARR_INT(a);

  darr_reserve(a, 10);

  printf("Printing capacity of dynamic array after reserving: %zu\n",
         darr_cap(a));

  darr_shrink_to_fit(a);

  printf("Printing capacity of dynamic array after shrinking to fit: %zu\n",
         darr_cap(a));

  printf("Printing the front element: %d\n", darr_front(a));
  printf("Printing the back element: %d\n", darr_back(a));
  printf("Printing the middle element: %d\n", darr_at(a, 1));

  int expected[] = {5, 4, 3};

  if (!memcmp(darr_data(a), expected, darr_size(a)))
    printf("The data and the expected values match\n");
  else
    printf("The data and the expected values don't match\n");
  
  printf("Is array empty? %s\n", (darr_empty(a) ? "yes" : "no"));
  printf("Clearing\n");
  darr_clear(a);
  printf("Is array empty? %s\n", (darr_empty(a) ? "yes" : "no"));

  darr_assign(a, 4, 37);

  printf("Printing after assigning four 37 values:\n");
  PRINT_DARR_INT(a);

  darr_pop_back(a);
  printf("Printing after popping back:\n");
  PRINT_DARR_INT(a);

  darr_insert(a, 1, 2, 7);
  printf("Printing after inserting:\n");
  PRINT_DARR_INT(a);

  int_arr b = {0};

  darr_copy(b, a);

  printf("Values of the copy array after copying:\n");
  PRINT_DARR_INT(b);

  darr_delete(b);

  darr_erase(a, 2, 2);

  printf("Values after erasing:\n");
  PRINT_DARR_INT(a);

  darr_delete(a);

  int_arr arr1 = {0};
  int_arr arr2 = {0};

  darr_new(arr1, 5);
  darr_new(arr2, 2);

  darr_assign(arr1, 5, 9);
  darr_assign(arr2, 2, 6);

  printf("Values of the first array: ");
  for (size_t i = 0; i < darr_size(arr1); i++)
    printf("%d ", darr_at(arr1, i));
  puts("\n");
  printf("Values of the second array: ");
  for (size_t i = 0; i < darr_size(arr2); i++)
    printf("%d ", darr_at(arr2, i));
  puts("\n");

  puts("Swapping");

  darr_swap(arr1, arr2);

  printf("Values of the first array: ");
  for (size_t i = 0; i < darr_size(arr1); i++)
    printf("%d ", darr_at(arr1, i));
  puts("\n");
  printf("Values of the second array: ");
  for (size_t i = 0; i < darr_size(arr2); i++)
    printf("%d ", darr_at(arr2, i));
  puts("\n");

  darr_delete(arr1);
  darr_delete(arr2);

  vec2_arr vecs = {0};

  darr_new(vecs, 5);

  darr_emplace(vecs, 0, 10.89, 2.23);
  darr_emplace(vecs, 1, 5.53, 2.5);
  darr_emplace(vecs, 2, -6, 3.14144124123);

  printf("Printing the 2D points that are emplaced:\n");

  for (size_t i = 0; i < darr_size(vecs); i++) {
    printf("Point %d : (%f, %f)\n", (int)(i + 1), darr_at(vecs, i).x, darr_at(vecs, i).y);
  }

  darr_delete(vecs);
}
