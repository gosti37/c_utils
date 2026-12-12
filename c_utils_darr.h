/*
 * Copyright (C) 2026  gosti37
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#ifndef C_UTILS_DARR_H
#define C_UTILS_DARR_H

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

/*Definitions for determining tye type of an array (MSVC compatibility not
 * guaranteed).*/

#define DARR_TYPE(a) __typeof__(a)

/*The definition to create a dynamic array type. You should first define a type
 * with this definition and use that type you defined to create new dynamic
 * arrays. You should set those arrays you created to {0} before initializing
 * and using those arrays in functions. The example is as below.

   typedef darr(int) int_arr;

   int_arr a = {0};
   (Or "a = {}" if you use C++ and don't want to get warnings,
   though both should work after initializing them with darr_new().)

   darr_new(a, 10);

   darr_push_back(a, 1);

   darr_delete(a);*/

#define darr(T)                                                         \
  struct {                                                              \
    T *data;                                                            \
    size_t size, cap;                                                   \
  }

/*Initializes a dynamic array and allocates initial_cap times data size amount
 * of memory to it.*/

#define darr_new(d_array, initial_cap)                                  \
  do {                                                                  \
    (d_array).size = 0;                                                 \
    (d_array).cap = 0;                                                  \
    size_t _darr_size = (initial_cap);                                  \
    (d_array).data = (DARR_TYPE((d_array).data))malloc(sizeof(*(d_array).data) * _darr_size); \
    if (!(d_array).data)                                                \
      break;                                                            \
    (d_array).cap = _darr_size;                                         \
  } while (0)

/*Frees a dynamic array's data and destroys it. The data is pointed to NULL
 * afterwards.*/

#define darr_delete(d_array)                                            \
  do {                                                                  \
    free((d_array).data);                                               \
    (d_array).data = NULL;                                              \
    (d_array).size = 0;                                                 \
    (d_array).cap = 0;                                                  \
  } while (0)

/*Returns the size of the array.*/

#define darr_size(d_array) (d_array).size

/*Resizes the array to new_size. If new_size is smaller than the current size,
 *the data gets truncated.*/

#define darr_resize(d_array, new_size)                                  \
  do {                                                                  \
    size_t _darr_size = (new_size);                                     \
    if (_darr_size == 0) {                                              \
      darr_delete(d_array);                                             \
      break;                                                            \
    }                                                                   \
    DARR_TYPE((d_array).data) _darr_tmp = (DARR_TYPE((d_array).data))realloc(\
                                          (d_array).data,               \
                                          _darr_size * sizeof(*(d_array).data)); \
    if (!_darr_tmp)                                                     \
      break;                                                            \
    (d_array).data = _darr_tmp;                                         \
    (d_array).cap = _darr_size;                                         \
    if ((d_array).size > _darr_size)                                    \
      (d_array).size = _darr_size;                                      \
  } while (0)

/*Returns the capacity of the dynamic array at the moment.*/

#define darr_cap(d_array) (d_array).cap

/*Returns a boolean value whether the array is empty or not. True if it's empty,
 * false if not*/

#define darr_empty(d_array) ((d_array).size == 0)

/*Reserves new_size amount of space to dynamic array. It must be bigger than the
 * current capacity.*/

#define darr_reserve(d_array, new_size)                                 \
  do {                                                                  \
    size_t _darr_size = (new_size);                                     \
    if (_darr_size <= (d_array).cap)                                    \
      break;                                                            \
    DARR_TYPE((d_array).data) _darr_tmp = (DARR_TYPE((d_array).data))realloc( \
        (d_array).data, _darr_size * sizeof(*(d_array).data));          \
    if (!_darr_tmp)                                                     \
      break;                                                            \
    (d_array).data = _darr_tmp;                                         \
    (d_array).cap = _darr_size;                                         \
  } while (0)

/*Resizes the dynamic array to fit the size, freeing unused memory.*/

#define darr_shrink_to_fit(d_array)                                     \
  do {                                                                  \
    darr_resize((d_array), (d_array).size);                             \
  } while (0)

/*Returns the element of the dynamic array at the entered index.*/

#define darr_at(d_array, index) (d_array).data[(index)]

/*Returns the first element of the dynamic array.*/

#define darr_front(d_array) (d_array).data[0]

/*Returns the last element of the dynamic array.*/

#define darr_back(d_array) (d_array).data[(d_array).size - 1]

/*Null terminates the array but the NULL element gets overwritten when a
 * pushback happens. This should be used before using darr_data if you want to
 * get a null terminated array.*/

#define darr_null_terminate(d_array)                                    \
  do {                                                                  \
    if ((d_array).size + 1 > (d_array).cap)                             \
      darr_reserve((d_array), (d_array).size + 1);                      \
    memset(&(d_array).data[(d_array).size],                             \
           0,                                                           \
           sizeof(*(d_array).data));                                    \
  } while (0)

/*Returns the C-style data of the dynamic array.*/

#define darr_data(d_array) (d_array).data

/*Assigns count amount of elements to the dynamic array. Reserves space if count
 * if bigger than the current capacity*/

#define darr_assign(d_array, count, element)                            \
  do {                                                                  \
    size_t _darr_size_asg = (count);                                    \
    DARR_TYPE(*(d_array).data) _darr_elem_asg = (element);              \
    if (_darr_size_asg > (d_array).cap)                                 \
      darr_reserve((d_array), _darr_size_asg);                          \
    (d_array).size = _darr_size_asg;                                    \
    for (size_t _darr_i = 0; _darr_i < (d_array).size; _darr_i++)       \
      (d_array).data[_darr_i] = _darr_elem_asg;                         \
  } while (0)

/*Pushes an element at the end of the dynamic array.*/

#define darr_push_back(d_array, element)                                \
  do {                                                                  \
    if ((d_array).size + 1 > (d_array).cap)                             \
      darr_reserve((d_array), ((d_array).size ? (d_array).size * 2 : 8)); \
    (d_array).data[(d_array).size] = (element);                         \
    (d_array).size++;                                                   \
  } while (0)

/*Removes an element from the end of the dynamic array.*/

#define darr_pop_back(d_array)                                          \
  do {                                                                  \
    if ((d_array).size > 0)                                             \
      (d_array).size--;                                                 \
  } while (0)

/*Takes an uninitialized dynamic array as "copy", initializes it and copies the
 * data of the "original" dynamic array to the "copy" one. You should remember
 * to destroy the "copy" after this function.*/

#define darr_copy(copy, original)                                       \
  do {                                                                  \
    darr_new((copy), (original).cap);                                   \
    memcpy(&(copy).data[0], &(original).data[0],                        \
           (original).size * sizeof(*(original).data));                 \
    (copy).size = (original).size;                                      \
  } while (0)

/*Inserts "amount" of elements starting from the entered "pos" position of the
 * dynamic array.*/

#define darr_insert(d_array, pos, amount, element)                      \
  do {                                                                  \
    size_t _darr_pos = (pos);                                           \
    if (_darr_pos > (d_array).size) break;                              \
    size_t _darr_amount = (amount);                                     \
    DARR_TYPE(*(d_array).data) _darr_elem = (element);                  \
    if ((d_array).size + _darr_amount > (d_array).cap)                  \
      darr_reserve((d_array), (d_array).size + _darr_amount);           \
    memmove(&(d_array).data[_darr_pos + _darr_amount],                  \
            &(d_array).data[_darr_pos],                                 \
            ((d_array).size - _darr_pos) * sizeof(*(d_array).data));    \
    for (size_t _darr_i = _darr_pos; _darr_i < _darr_pos + _darr_amount; _darr_i++) \
      (d_array).data[_darr_i] = _darr_elem;                             \
    (d_array).size += _darr_amount;                                     \
  } while (0)

/*Erases "amount" of elements starting from the "pos" position of the dynamic
 * arrays. If the "pos" value is bigger than the array size or the sum of "pos"
 * and "amount" is also bigger than the array size it breaks.*/

#define darr_erase(d_array, pos, amount)                                \
  do {                                                                  \
    size_t _darr_pos = (pos);                                           \
    size_t _darr_amount = (amount);                                     \
    if (_darr_pos > (d_array).size ||                                   \
        _darr_pos + _darr_amount > (d_array).size)                      \
      break;                                                            \
    memmove(&(d_array).data[_darr_pos],                                 \
            &(d_array).data[_darr_pos + _darr_amount],                  \
            ((d_array).size - _darr_pos - _darr_amount)                 \
            * sizeof(*(d_array).data));                                 \
    (d_array).size -= _darr_amount;                                     \
  } while (0)

/*Swaps the value of two dynamic arrays.*/

#define darr_swap(d_array1, d_array2)                                   \
  do {                                                                  \
    DARR_TYPE((d_array1)) _darr_t = (d_array1);                         \
    (d_array1) = (d_array2);                                            \
    (d_array2) = _darr_t;                                               \
  } while (0)

/*Clears the dynamic array.*/

#define darr_clear(d_array)                                             \
  do {                                                                  \
    (d_array).size = 0;                                                 \
  } while (0)

/*Constructs an element and inserts it at the "pos" position of the dynamic
 * array.*/

#define darr_emplace(d_array, pos, ...)                                 \
  do {                                                                  \
    DARR_TYPE(*(d_array).data) _darr_element = {__VA_ARGS__};           \
    darr_insert((d_array), (pos), 1, _darr_element);                    \
  } while (0)

#endif // C_UTILS_DARR_H
