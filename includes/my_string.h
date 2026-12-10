#ifndef MY_STRING_H
#define MY_STRING_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h> 
#include <stdlib.h>
#include "my_attributes.h"
#include "my_char.h"

// Returns the number of chars before '\0'. NULL counts as an empty string.
size_t my_strlen(const char *str);

// Same as my_strlen, but never reads more than max_len bytes.
size_t my_strnlen(const char *str, size_t max_len);

// Compares two strings byte by byte, as unsigned char.
// Returns < 0, 0 or > 0. Only the sign is meaningful.
// NULL counts as an empty string.
int my_strcmp(const char *s1, const char *s2);

// Same as my_strcmp, but compares at most max_len chars.
// Returns 0 if max_len is 0.
int my_strncmp(const char *s1, const char *s2, size_t max_len);

// Returns true if both strings are equal. NULL counts as an empty string.
bool my_streq(const char *s1, const char *s2);

// Copies src into dest, writing at most dest_size bytes including '\0'.
// dest is always terminated if dest_size > 0.
// Returns the length of src. If the result is >= dest_size, src was truncated.
// NULL src counts as "". NULL dest is treated as dest_size == 0.
// dest and src must not overlap.
size_t my_strlcpy(char *restrict dest, const char *restrict src, size_t dest_size);

// Appends src to the end of dest. dest_size is the full size of dest.
// dest is always terminated if it was terminated before.
// Returns the length of the string it tried to build (dest + src).
// If the result is >= dest_size, src was truncated.
// If dest has no '\0' within dest_size, nothing is written.
// NULL src counts as "". NULL dest is treated as dest_size == 0.
// dest and src must not overlap.
size_t my_strlcat(char *restrict dest, const char *restrict src, size_t dest_size);

// Returns a new copy of src, allocated with malloc.
// The caller owns the copy and must free it.
// Returns NULL if src is NULL or if allocation fails.
MY_NODISCARD char *my_strdup(const char *src);

// Same as my_strdup, but copies at most max_len chars.
// The copy is always terminated.
MY_NODISCARD char *my_strndup(const char *src, size_t max_len);

// Finds the first occurrence of needle in haystack.
// Returns a pointer inside haystack: do not free it.
// Returns haystack itself if needle is empty.
// Returns NULL if needle is not found or if an argument is NULL.
const char *my_strstr(const char *haystack, const char *needle);

// Reverses str in place. Does nothing if str is NULL.
// Reverses bytes, not characters: multibyte UTF-8 chars will be broken.
void my_revstr(char *str);

// Converts every ASCII letter of str to uppercase, in place.
void my_strupcase(char *str);

// Converts every ASCII letter of str to lowercase, in place.
void my_strlowcase(char *str);

// Capitalizes each word of str, in place: first char uppercase, rest
// lowercase. A word is a run of ASCII letters and digits.
// Example: "hey, how are you? 42WORds" -> "Hey, How Are You? 42words"
void my_strcapitalize(char *str);

// A function that tests one char, like my_isdigit.
typedef bool (*my_char_predicate)(char);

// Returns true if str has at least one char and predicate is true for all.
// Returns false for "", NULL str or NULL predicate.
bool my_str_all(const char *str, my_char_predicate predicate);

// All return false for "" and NULL. ASCII only.
bool my_str_isalpha(const char *str);       // letters only
bool my_str_isnum(const char *str);         // digits only: "-42" is false
bool my_str_islower(const char *str);       // lowercase letters only
bool my_str_isupper(const char *str);       // uppercase letters only
bool my_str_isprintable(const char *str);   // printable ASCII only

// Counts the chars of str equal to c. Returns 0 if str is NULL or c is '\0'.
size_t my_str_count_char(const char *str, char c);

// Same as my_str_count_char, but ignores ASCII case: 'a' also counts 'A'.
size_t my_str_count_char_nocase(const char *str, char c);

// Counts the chars of str for which predicate is true.
// Returns 0 if str or predicate is NULL.
size_t my_str_count_if(const char *str, my_char_predicate predicate);

#endif