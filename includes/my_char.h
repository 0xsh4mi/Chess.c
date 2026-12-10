#ifndef MY_CHAR_H
#define MY_CHAR_H

// ASCII only. Any other byte (accented letters, UTF-8 parts) is not a
// letter for these functions, and case conversion leaves it unchanged.

static inline bool my_isupper(char c)
{
    return c >= 'A' && c <= 'Z';
}

static inline bool my_islower(char c)
{
    return c >= 'a' && c <= 'z';
}

static inline bool my_isalpha(char c)
{
    return my_isupper(c) || my_islower(c);
}

static inline bool my_isdigit(char c)
{
    return c >= '0' && c <= '9';
}

static inline bool my_isalnum(char c)
{
    return my_isalpha(c) || my_isdigit(c);
}

static inline char my_toupper(char c)
{
    return my_islower(c) ? (char)(c - 'a' + 'A') : c;
}

static inline char my_tolower(char c)
{
    return my_isupper(c) ? (char)(c - 'A' + 'a') : c;
}

// Printable ASCII: from ' ' (space) to '~'.
static inline bool my_isprint(char c)
{
    return c >= ' ' && c <= '~';
}
#endif