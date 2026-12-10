#include "my_string.h"

size_t my_strlen(const char *str)
{
    if (str == NULL)
        return 0;

    size_t length = 0;

    while (str[length] != '\0')
        length++;
    return length;
}

size_t my_strnlen(const char *str, size_t max_len)
{
    if (str == NULL)
        return 0;

    size_t length = 0;

    while (length < max_len && str[length] != '\0')
        length++;
    return length;
}

int my_strcmp(const char *s1, const char *s2)
{
    // Treat NULL as "" so the loop below never needs to check for it.
    const unsigned char *left = (const unsigned char *)(s1 != NULL ? s1 : "");
    const unsigned char *right = (const unsigned char *)(s2 != NULL ? s2 : "");
    size_t index = 0;

    // Stop at the first difference or at the end of left.
    while (left[index] != '\0' && left[index] == right[index])
        index++;
    return left[index] - right[index];
}

int my_strncmp(const char *s1, const char *s2, size_t max_len)
{
    const unsigned char *left = (const unsigned char *)(s1 != NULL ? s1 : "");
    const unsigned char *right = (const unsigned char *)(s2 != NULL ? s2 : "");

    for (size_t index = 0; index < max_len; index++) {
        // A difference, or the end of both strings: the answer is known.
        if (left[index] != right[index] || left[index] == '\0')
            return left[index] - right[index];
    }
    return 0;
}

bool my_streq(const char *s1, const char *s2)
{
    return my_strcmp(s1, s2) == 0;
}

size_t my_strlcpy(char *restrict dest, const char *restrict src, size_t dest_size)
{
    const char *source = src != NULL ? src : "";
    size_t source_len = my_strlen(source);

    // Nowhere to write: only report the length needed.
    if (dest == NULL || dest_size == 0)
        return source_len;

    // Copy what fits and keep one byte for '\0'.
    size_t copy_len = source_len < dest_size ? source_len : dest_size - 1;

    for (size_t index = 0; index < copy_len; index++)
        dest[index] = source[index];
    dest[copy_len] = '\0';
    return source_len;
}

size_t my_strlcat(char *restrict dest, const char *restrict src, size_t dest_size)
{
    const char *source = src != NULL ? src : "";

    if (dest == NULL)
        return my_strlen(source);

    // Never read past the buffer, even if dest is not terminated.
    size_t dest_len = my_strnlen(dest, dest_size);

    // No '\0' in dest: it is not a valid string, so write nothing.
    if (dest_len == dest_size)
        return dest_size + my_strlen(source);

    // Copy src into the space left after the current content.
    return dest_len + my_strlcpy(dest + dest_len, source, dest_size - dest_len);
}

char *my_strndup(const char *src, size_t max_len)
{
    if (src == NULL)
        return NULL;

    size_t length = my_strnlen(src, max_len);

    // length + 1 would wrap to 0 and allocate a tiny buffer.
    if (length == SIZE_MAX)
        return NULL;

    char *copy = malloc(length + 1);

    if (copy == NULL)
        return NULL;
    for (size_t index = 0; index < length; index++)
        copy[index] = src[index];
    copy[length] = '\0';
    return copy;
}

char *my_strdup(const char *src)
{
    return my_strndup(src, SIZE_MAX);
}

const char *my_strstr(const char *haystack, const char *needle)
{
    if (haystack == NULL || needle == NULL)
        return NULL;

    // The empty string is found at the start of any string.
    if (*needle == '\0')
        return haystack;

    for (const char *start = haystack; *start != '\0'; start++) {
        const char *text = start;
        const char *pattern = needle;

        // Advance while both match.
        while (*pattern != '\0' && *text == *pattern) {
            text++;
            pattern++;
        }

        // Reached the end of needle: every char matched.
        if (*pattern == '\0')
            return start;

        // Reached the end of haystack first: no later start can fit needle.
        if (*text == '\0')
            return NULL;
    }
    return NULL;
}

static void swap_chars(char *first, char *second)
{
    char saved = *first;

    *first = *second;
    *second = saved;
}

void my_revstr(char *str)
{
    if (str == NULL)
        return;

    size_t length = my_strlen(str);

    // 0 or 1 char: already reversed. Also prevents length - 1 from wrapping.
    if (length < 2)
        return;

    size_t left = 0;
    size_t right = length - 1;

    // Swap the two ends and move both toward the middle.
    while (left < right) {
        swap_chars(&str[left], &str[right]);
        left++;
        right--;
    }
}

// Applies transform to every char of str, in place.
static void transform_chars(char *str, char (*transform)(char))
{
    if (str == NULL)
        return;
    for (size_t index = 0; str[index] != '\0'; index++)
        str[index] = transform(str[index]);
}

void my_strupcase(char *str)
{
    transform_chars(str, my_toupper);
}

void my_strlowcase(char *str)
{
    transform_chars(str, my_tolower);
}

void my_strcapitalize(char *str)
{
    if (str == NULL)
        return;

    bool at_word_start = true;

    for (size_t index = 0; str[index] != '\0'; index++) {
        char current = str[index];

        // Any other char ends the current word.
        if (!my_isalnum(current)) {
            at_word_start = true;
            continue;
        }
        str[index] = at_word_start ? my_toupper(current) : my_tolower(current);
        at_word_start = false;
    }
}

bool my_str_all(const char *str, my_char_predicate predicate)
{
    if (str == NULL || predicate == NULL || str[0] == '\0')
        return false;
    for (size_t index = 0; str[index] != '\0'; index++) {
        if (!predicate(str[index]))
            return false;
    }
    return true;
}

bool my_str_isalpha(const char *str)
{
    return my_str_all(str, my_isalpha);
}

bool my_str_isnum(const char *str)
{
    return my_str_all(str, my_isdigit);
}

bool my_str_islower(const char *str)
{
    return my_str_all(str, my_islower);
}

bool my_str_isupper(const char *str)
{
    return my_str_all(str, my_isupper);
}

bool my_str_isprintable(const char *str)
{
    return my_str_all(str, my_isprint);
}

size_t my_str_count_char(const char *str, char c)
{
    if (str == NULL)
        return 0;

    size_t count = 0;

    for (size_t index = 0; str[index] != '\0'; index++) {
        if (str[index] == c)
            count++;
    }
    return count;
}

size_t my_str_count_char_nocase(const char *str, char c)
{
    if (str == NULL)
        return 0;

    char target = my_tolower(c);
    size_t count = 0;

    for (size_t index = 0; str[index] != '\0'; index++) {
        if (my_tolower(str[index]) == target)
            count++;
    }
    return count;
}

size_t my_str_count_if(const char *str, my_char_predicate predicate)
{
    if (str == NULL || predicate == NULL)
        return 0;

    size_t count = 0;

    for (size_t index = 0; str[index] != '\0'; index++) {
        if (predicate(str[index]))
            count++;
    }
    return count;
}