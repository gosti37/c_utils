#define C_UTILS_STRING_IMPLEMENTATION

#include "c_utils_string.h"
#include <stdio.h>
#include <stdint.h>

int main(void) {
  string s = str_new("Hello String!");

  printf("%s\n", str_to_c(&s));

  printf("First char = %c\n", str_front(&s));
  printf("Last char = %c\n", str_back(&s));
  printf("Char 'o' = %c\n", str_at(&s, 4));

  printf("String length = %zu\n", str_len(&s));
  printf("String capacity = %zu\n", str_cap(&s));

  str_resize(&s, 100);

  printf("String capacity expanded = %zu\n", str_cap(&s));

  str_resize(&s, 6);

  printf("String capacity shrinked = %zu\n", str_cap(&s));

  printf("Shrinked string = %s\n", str_to_c(&s));

  printf("String emptiness = %d\n", str_empty(&s));

  str_clear(&s);

  printf("Cleared string = %s\n", str_to_c(&s));

  printf("String emptiness after clear = %d\n", str_empty(&s));

  str_delete(&s);

  string str1 = str_new("C ");
  string str2 = str_new("Utilities");

  str_reserve(&str1, 100);

  printf("String capacity before fitted = %zu\n", str_cap(&str1));

  str_shrink_to_fit(&str1);

  printf("String capacity after fitted = %zu\n", str_cap(&str1));

  printf("String before appended = %s\n", str_to_c(&str1));

  str_append(&str1, &str2);

  printf("String after appended = %s\n", str_to_c(&str1));

  str_push_back(&str1, '!');

  printf("String after pushed back = %s\n", str_to_c(&str1));

  str_pop_back(&str1);

  printf("String after popped back = %s\n", str_to_c(&str1));

  str_pop_front(&str1);
  str_pop_front(&str1);

  printf("String after popped front 2 times = %s\n", str_to_c(&str1));

  string assigned_str = str_new("This string is assigned");

  str_assign(&str1, &assigned_str);

  str_delete(&assigned_str);

  printf("String after assigning = %s\n", str_to_c(&str1));

  string inserted_str = str_new(" inserted and");

  str_insert(&str1, &inserted_str, 14);

  printf("String after inserting = %s\n", str_to_c(&str1));

  str_delete(&inserted_str);

  str_erase(&str1, 15, 13);

  printf("String after erasing = %s\n", str_to_c(&str1));

  string replacing_str = str_new("has been replaced");

  str_replace(&str1, &replacing_str, 12, 11);

  str_delete(&replacing_str);

  printf("String after replacing = %s\n", str_to_c(&str1));
  
  str_delete(&str1);
  str_delete(&str2);

  string string1 = str_new("This was string 1");
  string string2 = str_new("This was string 2");

  printf("String 1 before swapping = %s\n", str_to_c(&string1));
  printf("String 2 before swapping = %s\n", str_to_c(&string2));

  str_swap(&string1, &string2);

  printf("String 1 after swapping = %s\n", str_to_c(&string1));
  printf("String 2 after swapping = %s\n", str_to_c(&string2));

  str_delete(&string1);
  str_delete(&string2);

  string searched_string = str_new("A string getting ready to get searched");
  string searched_content = str_new("get");

  printf("String to search = %s\n", str_to_c(&searched_string));
  printf("Content to be searched for = %s\n", str_to_c(&searched_content));

  size_t res = str_find(&searched_string, &searched_content, 0, 3);

  if (res < SIZE_MAX - 1)
    printf("Found content in string at index: %zu\n", res);
  else
    printf("Could not find content in string\n");

  printf("Content to be searched the last occurance of = %s\n",
         str_to_c(&searched_content));

  res = str_rfind(&searched_string, &searched_content, 29, 3);

  if (res < SIZE_MAX - 1)
    printf("Found content in string at index: %zu\n", res);
  else
    printf("Could not find content in string\n");

  string searched_content2 = str_new("rax");

  printf("Content to be searched for next = %s\n", str_to_c(&searched_content2));

  res = str_find(&searched_string, &searched_content2, 0, 3);

  if (res < SIZE_MAX - 1)
    printf("Found content in string\n");
  else
    printf("Could not find content in string: %s\n",
           str_to_c(&searched_content2));

  char c_string[23];

  str_copy(&searched_string, c_string, 0, 22);

  printf("C string after copying from c_utils string: %s\n", c_string);

  string substring = str_substr(&searched_string, 9, 13);

  printf("Substring from string: %s\n", str_to_c(&substring));

  str_delete(&substring);
  str_delete(&searched_string);
  str_delete(&searched_content);
  str_delete(&searched_content2);

  string compared_str1 = str_new("Hello String");
  string compared_str2 = str_new("Hello Str1ng");
  string compared_str3 = str_new(NULL);

  printf("String 1: %s\n", str_to_c(&compared_str1));
  printf("String 2: %s\n", str_to_c(&compared_str2));
  printf("String 3(NULL): %s\n", (str_to_c(&compared_str3) ? str_to_c(&compared_str3) : "(null)"));

  int bigger = str_compare(&compared_str1, &compared_str2);

  if (bigger > 0)
    printf("String 1 is bigger than string 2\n");
  else if (bigger < 0)
    printf("String 2 is bigger than string 1\n");

  bigger = str_compare(&compared_str1, &compared_str3);

  if (bigger > 0)
    printf("String 1 is bigger than string 3\n");
  else if (bigger < 0)
    printf("String 3 is bigger than string 1\n");

  str_delete(&compared_str1);
  str_delete(&compared_str2);
  str_delete(&compared_str3);
}
