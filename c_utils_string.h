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

#ifndef C_UTILS_STRING_H
#define C_UTILS_STRING_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/*DECLARATIONS*/

/*String declarations*/

typedef struct {
  char *data;
  size_t len;
  size_t cap;
} string;

/*Function that creates a new string with allocated memory and returns it->*/

string str_new(const char *str);

/*Function that creates a new string with allocated memory that takes entered
 * data and length and if the data does not have a null-terminator it adds
 * one.*/

string str_new_n(const char *str, size_t len);

/*Function that destroys a string, points the data to NULL and frees the allocated memory.*/
  
void str_delete(string *str);

/*Returns the first char of string->*/

char str_front(const string *str);

/*Returns the last char of string.*/
  
char str_back(const string *str);

/*Returns the length of the string.*/

size_t str_len(const string *str);

/*Returns the capacity of the string.*/
  
size_t str_cap(const string *str);

/*Resizes string to the value requested. Truncates characters if value smaller
 * than current size. Does not change text. Doesn't do anything if current size
 * is equal to requested size. Returns -1 on allocation error and the string
 * stays the same. 0 on success.*/

int str_resize(string *str, size_t size);

/*Reserves space to string. Doesn't do anything if requested size is equal to or
 * less than current capacity. Does not change text. Returns -1 on allocation
 * error and the string stays the same. 0 on success.*/

int str_reserve(string *str, size_t size);

/*Clears the string data-> The string can still be used.*/

void str_clear(string *str);

/*Returns boolean true if string is empty, false if not.*/

bool str_empty(const string *str);

/*Shrinks string capacity to fit the string length.*/

int str_shrink_to_fit(string *str);

/*Returns the char at passed index. If passed index is bigger than length, it
 * returns an empty char.*/

char str_at(const string *str, size_t idx);

/*Appends another string to the passed first string. Returns -1 on failure. If
 * the string that is wanted to be appended is empty, it returns 0 and nothing
 * happens.*/

int str_append(string *str1, const string *str2);

/*Pushes back a single char to string. Returns -1 on failure and nothing happens
 * to the original string.*/

int str_push_back(string *str, const char ch);

/*Assigns second string to the first one, getting rid of the old content.
 * Increases string capacity if not enough. Returns -1 on any point of
 * failure.*/

int str_assign(string *str1, const string *str2);

/*Inserts the second string into the first one from the position of passed
 * index. Returns -1 at any point of failure.*/

int str_insert(string *str1, const string *str2, size_t idx);

/*Removes chars starting from position n to the length of l. If l is bigger than
 * the length of content after n position, it just removes everything after
 * it. Returns -1 if n is bigger than length.*/

int str_erase(string *str, size_t pos, size_t len);

/*Deletes len amount of chars from first string starting at the position pos, then
 * inserts the second string from position pos. Returns -1 at any point of
 * failure.*/

int str_replace(string *str1, const string *str2, size_t pos, size_t len);

/*Swaps the content of two strings.*/

int str_swap(string *str1, string *str2);

/*Pops one char off the string.*/

int str_pop_back(string *str);

/*Pops one char from the front of the string.*/

int str_pop_front(string *str);

/*Returns the C-style string version of entered string.*/

const char *str_to_c(const string *str);

/*Searches the second string in the first one starting from position pos. len means
 * the amount of chars that should match. Returns the index where the first
 * chars match. If the searched content is longer than the searched string or if
 * it can't find it, it returns SIZE_MAX - 1.*/

size_t str_find(const string *haystack, const string *needle, size_t pos, size_t len);

/*Copies len amount of chars to the passed C-style string starting from position
 * pos. Returns -1 if pos is bigger than string length.*/

int str_copy(const string *str, char *c_str, size_t pos, size_t len);

/*Searches the string for the last occurance of the second strings content.
 * Takes pos as the position of the last character to search from. len is the amount
 * of chars that should match. If it can not find it, or the second string is
 * larger tham the first, it returns SIZE_T - 1. If pos is bigger than the string
 * length, it searches the whole string. Returns the index of the first char of
 * the last occurance of the searched content.*/

size_t str_rfind(const string *haystack, const string *needle, size_t pos, size_t len);

/*Returns a newly constructed string with the content of the string
 * starting from position pos and includes len amount of chars. The returned
 * string's content is set to NULL if pos is bigger than the strings length
 * or len equals to zero. If len is bigger than the amount of chars after position
 * pos, it just includes everything after pos.*/

string str_substr(const string *str, size_t pos, size_t len);

/*Compares two strings. Returns 1 if the first string is bigger, -1 if the
 * second string is bigger, 0 if they're equal. It first compares the length of
 * the strings and if both are same it compares each character. If a char in one
 * of the strings is bigger in binary value that string is bigger.*/

int str_compare(const string *str1, const string *str2);
  
#ifdef __cplusplus
}
#endif

#endif //C_UTILS_STRING_H

#ifdef C_UTILS_STRING_IMPLEMENTATION

/*DEFINITIONS*/

/*String definitions*/

string str_new(const char *str) {
  string s;
  s.data = NULL;
  s.len = 0;
  s.cap = 0;
  if (str != NULL) {
    size_t n = strlen(str);
    s.data = (char*)malloc(n + 1);
    if (s.data == NULL)
      return s;
    memcpy(s.data, str, n + 1);
    s.len = n;
    s.cap = n + 1;
    return s;
  }
  return s;
}

string str_new_n(const char *str, size_t len) {
  if (str[len] == '\0')
    return str_new(str);
  else {
    char temp[len + 1];

    temp[len] = '\0';

    memcpy(temp, str, len);

    return str_new(temp);
  }
}

void str_delete(string *str) {
  free(str->data);
  str->data = NULL;
  str->len = 0;
  str->cap = 0;
}

char str_front(const string *str) {
  if (!str->data)
    return '\0';
  
  return str->data[0];
}
char str_back(const string *str) {
  if (!str->data)
    return '\0';
  
  return str->data[str->len - 1];
}

size_t str_len(const string *str) { return str->len; }
size_t str_cap(const string *str) { return str->cap; }

int str_resize(string *str, size_t size) {
  if (size == str->cap)
    return 0;

  if (size == 0) {
    str_delete(str);
    return 0;
  }

  char *tmp = (char*)realloc(str->data, size + 1);
  if (!tmp)
    return -1;

  str->data = tmp;
  str->cap = size;

  if (str->len > size - 1)
    str->len = size - 1;

  str->data[str->len] = '\0';

  return 0;
}

int str_reserve(string *str, size_t size) {
  if (size < str->cap || size == str->cap)
    return 0;

  char *tmp = (char*)realloc(str->data, size);
  if (!tmp)
    return -1;

  str->data = tmp;
  str->cap = size;

  return 0;
}

void str_clear(string *str) {
  str->data[0] = '\0';
  str->len = 0;
}

bool str_empty(const string *s) { return (s->len == 0); }

int str_shrink_to_fit(string *str) {
  if (str->len == 0)
    return 0;

  if (str_resize(str, str->len) < 0)
    return -1;

  str->cap = str->len + 1;

  return 0;
}

char str_at(const string *str, size_t idx) {
  if (idx > str->len - 1 || !str->data)
    return '\0';
  
  return str->data[idx];
}

int str_append(string *str1, const string *str2) {
  if (str_empty(str2))
    return 0;

  if (str1->cap < str1->len + str2->len + 1)
    if (str_reserve(str1, str1->len + str2->len + 1) < 0)
      return -1;

  memmove(str1->data + str1->len, str2->data, str2->len);
  str1->len += str2->len;

  str1->data[str1->len] = '\0';

  return 0;
}

int str_push_back(string *str, const char ch) {
  if (str->cap < str->len + 2)
    if (str_reserve(str, str->len + 2) < 0)
      return -1;

  memmove(str->data + str->len, &ch, 1);
  str->len++;
  str->data[str->len] = '\0';

  return 0;
}

int str_assign(string *str1, const string *str2) {
  if (!str1->data || !str2->data)
    return -1;
  
  if (str1->cap < str2->len + 1)
    if (str_reserve(str1, str2->len + 1) < 0)
      return -1;

  str_clear(str1);

  memmove(str1->data, str2->data, str2->len);

  str1->len = str2->len;
  str1->data[str1->len] = '\0';

  return 0;
}

int str_insert(string *str1, const string *str2, size_t idx) {
  if (idx > str1->len)
    return -1;

  if (str1->cap < str1->len + str2->len + 1)
    if (str_reserve(str1, str1->len + str2->len + 1) < 0)
      return -1;

  memmove(str1->data + idx + str2->len, str1->data + idx, str1->len - idx);
  memmove(str1->data + idx, str2->data, str2->len);

  str1->len += str2->len;
  str1->data[str1->len] = '\0';

  return 0;
}

int str_erase(string *str, size_t pos, size_t len) {
  if (!str->data)
    return -1;
  if (pos > str->len)
    return -1;

  if (len > str->len - pos)
    len = str->len - pos;

  memmove(str->data + pos, str->data + pos + len, str->len - pos - len);

  str->len -= len;
  str->data[str->len] = '\0';

  return 0;
}

int str_replace(string *str1, const string *str2, size_t pos, size_t len) {
  if (str_erase(str1, pos, len) < 0)
    return -1;

  if (str_insert(str1, str2, pos) < 0)
    return -1;

  return 0;
}

int str_swap(string *str1, string *str2) {
  string tmp1 = str_new(str1->data);
  string tmp2 = str_new(str2->data);

  str_assign(str1, &tmp2);
  str_assign(str2, &tmp1);

  str_delete(&tmp1);
  str_delete(&tmp2);

  return 0;
}

int str_pop_back(string *str) {
  if (str->len == 0)
    return -1;
  
  str->len--;
  str->data[str->len] = '\0';

  return 0;
}

int str_pop_front(string *str) {
  if (str->len == 0)
    return -1;

  str->len--;

  memmove(str->data, str->data + 1, str->len);

  str->data[str->len] = '\0';

  return 0;
}

const char *str_to_c(const string *str) {
  if (!str->data)
    return "(null)";
  
  return str->data;
}

size_t str_find(const string *haystack, const string *needle, size_t pos, size_t len) {
  if (needle->len > haystack->len)
    return -1;

  if (pos > haystack->len)
    return -1;

  size_t c = 0;
  size_t f = 0;
  size_t idx = -1;
  bool idx_is_set = false;

  for (size_t i = pos; i < haystack->len - pos; i++) {
    if (f == len)
      return idx;

    if (haystack->data[i] == needle->data[c]) {
      c++;
      f++;
      if (!idx_is_set) {
        idx = i;
        idx_is_set = true;
      }
      continue;
    } else {
      c = 0;
      f = 0;
      idx = -1;
      idx_is_set = false;
      continue;
    }
  }

  return idx;
}

int str_copy(const string *str, char *c_str, size_t pos, size_t len) {
  if (pos > str->len)
    return -1;

  if (len > str->len - pos)
    len = str->len - pos;

  size_t l_a = 0;

  for (size_t i = pos; l_a < len; i++) {
    c_str[l_a] = str->data[i];
    l_a++;
  }

  return 0;
}

size_t str_rfind(const string *haystack, const string *needle, size_t pos, size_t len) {
  if (needle->len > haystack->len)
    return -1;

  if (pos > haystack->len)
    pos = haystack->len - 1;

  size_t c = needle->len - 1;
  size_t f = 0;
  size_t idx = -1;

  for (size_t i = pos; i < SIZE_MAX - 1; i--) {
    if (f == len)
      return idx;

    if (haystack->data[i] == needle->data[c]) {
      c--;
      f++;
      if (f == len)
        idx = i;
    } else {
      c = needle->len - 1;
      f = 0;
      idx = -1;
    }
  }

  return idx;
}

string str_substr(const string *str, size_t pos, size_t len) {
  if (pos >= str->len || len == 0)
    return str_new(NULL);
  if (len > str->len - pos)
    len = str->len - pos;

  return str_new_n(str_to_c(str) + pos, len);
}

int str_compare(const string *str1, const string *str2) {
  if (str1->len != str2->len)
    return (str1->len > str2->len ? 1 : -1);

  for (size_t i = 0; i < str1->len; i++) {
    if (str_at(str1, i) != str_at(str2, i))
      return (str_at(str1, i) > str_at(str2, i) ? 1 : -1);
  }

  return 0;
}

#endif //C_UTILS_STRING_IMPLEMENTATION
