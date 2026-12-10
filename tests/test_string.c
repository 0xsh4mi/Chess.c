// tests/test_string.c

#include <stdio.h>
#include <stdlib.h>
#include "my_string.h"

static int failures = 0;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            fprintf(stderr, "%s:%d: FAILED: %s\n", __FILE__, __LINE__,       \
                #condition);                                                 \
            failures++;                                                      \
        }                                                                    \
    } while (0)

static void test_strlen(void)
{
    CHECK(my_strlen("") == 0);
    CHECK(my_strlen("abc") == 3);
    CHECK(my_strlen(NULL) == 0);

    CHECK(my_strnlen("abcdef", 3) == 3);    // stops at the limit
    CHECK(my_strnlen("ab", 10) == 2);       // stops at '\0'
    CHECK(my_strnlen("abc", 0) == 0);
    CHECK(my_strnlen(NULL, 5) == 0);
}

static void test_strcmp(void)
{
    CHECK(my_strcmp("abc", "abc") == 0);
    CHECK(my_strcmp("abc", "abd") < 0);
    CHECK(my_strcmp("abd", "abc") > 0);
    CHECK(my_strcmp("ab", "abc") < 0);      // prefix sorts first
    CHECK(my_strcmp("", "") == 0);

    // Regression: the old version stopped early and said these were equal
    CHECK(my_strcmp("                                        a",
                    "                                        b") < 0);

    // Bytes above 127 sort after ASCII on every platform
    CHECK(my_strcmp("\xC3\xA9", "a") > 0);

    CHECK(my_strcmp(NULL, "") == 0);
    CHECK(my_strcmp(NULL, "a") < 0);
    CHECK(my_strcmp(NULL, NULL) == 0);

    CHECK(my_strncmp("abcX", "abcY", 3) == 0);
    CHECK(my_strncmp("abcX", "abcY", 4) < 0);
    CHECK(my_strncmp("abc", "xyz", 0) == 0);
    CHECK(my_strncmp("ab", "ab", 100) == 0);
    CHECK(my_strncmp(NULL, "", 5) == 0);

    CHECK(my_streq("quit", "quit"));
    CHECK(!my_streq("quit", "quit "));
    CHECK(my_streq(NULL, ""));
}

static void test_strlcpy(void)
{
    char buf[8];

    CHECK(my_strlcpy(buf, "abc", sizeof(buf)) == 3);
    CHECK(my_streq(buf, "abc"));

    // Exact fit: 7 chars + '\0'
    CHECK(my_strlcpy(buf, "1234567", sizeof(buf)) == 7);
    CHECK(my_streq(buf, "1234567"));

    // One char too many: truncated but terminated
    CHECK(my_strlcpy(buf, "12345678", sizeof(buf)) == 8);
    CHECK(my_streq(buf, "1234567"));

    CHECK(my_strlcpy(buf, "abcdefghijklmnop", sizeof(buf)) == 16);
    CHECK(my_streq(buf, "abcdefg"));

    CHECK(my_strlcpy(buf, "", sizeof(buf)) == 0);
    CHECK(buf[0] == '\0');

    CHECK(my_strlcpy(buf, NULL, sizeof(buf)) == 0);
    CHECK(buf[0] == '\0');
    CHECK(my_strlcpy(NULL, "abc", 10) == 3);

    // Size 0: nothing is written
    buf[0] = 'X';
    CHECK(my_strlcpy(buf, "abc", 0) == 3);
    CHECK(buf[0] == 'X');
}

static void test_strlcat(void)
{
    char buf[8] = "abc";

    CHECK(my_strlcat(buf, "def", sizeof(buf)) == 6);
    CHECK(my_streq(buf, "abcdef"));

    CHECK(my_strlcat(buf, "gh", sizeof(buf)) == 8);     // truncated
    CHECK(my_streq(buf, "abcdefg"));

    CHECK(my_strlcat(buf, "xyz", sizeof(buf)) == 10);   // already full
    CHECK(my_streq(buf, "abcdefg"));

    char exact[8] = "abc";
    CHECK(my_strlcat(exact, "defg", sizeof(exact)) == 7);
    CHECK(my_streq(exact, "abcdefg"));

    char empty[8] = "";
    CHECK(my_strlcat(empty, "", sizeof(empty)) == 0);
    CHECK(my_strlcat(empty, "ab", sizeof(empty)) == 2);
    CHECK(my_streq(empty, "ab"));

    // dest not terminated: nothing written, nothing read past the end
    char raw[4] = {'a', 'b', 'c', 'd'};
    CHECK(my_strlcat(raw, "x", sizeof(raw)) == 5);
    CHECK(raw[0] == 'a' && raw[3] == 'd');

    CHECK(my_strlcat(buf, "abc", 0) == 3);
    CHECK(my_strlcat(NULL, "abc", 10) == 3);
    CHECK(my_strlcat(empty, NULL, sizeof(empty)) == 2);
    CHECK(my_streq(empty, "ab"));
}

static void test_strdup(void)
{
    char *copy = my_strdup("hello");
    CHECK(copy != NULL && my_streq(copy, "hello"));
    free(copy);

    // The copy is independent from the original
    char original[] = "abc";
    copy = my_strdup(original);
    CHECK(copy != NULL && copy != original);
    if (copy != NULL) {
        copy[0] = 'X';
        CHECK(my_streq(original, "abc"));
    }
    free(copy);

    copy = my_strdup("");
    CHECK(copy != NULL && copy[0] == '\0');
    free(copy);

    CHECK(my_strdup(NULL) == NULL);
    CHECK(my_strndup(NULL, 5) == NULL);

    copy = my_strndup("abcdef", 3);
    CHECK(my_streq(copy, "abc"));
    free(copy);

    copy = my_strndup("ab", 10);
    CHECK(my_streq(copy, "ab"));
    free(copy);

    copy = my_strndup("abc", 0);
    CHECK(copy != NULL && copy[0] == '\0');
    free(copy);
}

static void test_strstr(void)
{
    const char *text = "hello world";

    CHECK(my_strstr(text, "world") == text + 6);
    CHECK(my_strstr(text, "o") == text + 4);         // first occurrence
    CHECK(my_strstr(text, "xyz") == NULL);
    CHECK(my_strstr(text, "") == text);              // empty needle

    // Regression: the old version returned NULL here
    const char *empty = "";
    CHECK(my_strstr(empty, "") == empty);

    CHECK(my_strstr("abc", "abcd") == NULL);         // needle longer
    CHECK(my_strstr("xxxxabc", "abcd") == NULL);     // runs out at the end
    CHECK(my_strstr("aaaab", "aab") != NULL);        // partial match first

    CHECK(my_strstr(NULL, "a") == NULL);
    CHECK(my_strstr(text, NULL) == NULL);
}

static void test_revstr(void)
{
    char empty[] = "";
    my_revstr(empty);
    CHECK(my_streq(empty, ""));

    char single[] = "a";
    my_revstr(single);
    CHECK(my_streq(single, "a"));

    // Regression: my_evil_str went out of bounds on even lengths
    char even[] = "ab";
    my_revstr(even);
    CHECK(my_streq(even, "ba"));

    char odd[] = "abc";
    my_revstr(odd);
    CHECK(my_streq(odd, "cba"));

    char longer[] = "abcdef";
    my_revstr(longer);
    CHECK(my_streq(longer, "fedcba"));

    my_revstr(NULL);    // must not crash
}

static void test_case(void)
{
    char mixed[] = "Hello, World 42!";
    my_strupcase(mixed);
    CHECK(my_streq(mixed, "HELLO, WORLD 42!"));
    my_strlowcase(mixed);
    CHECK(my_streq(mixed, "hello, world 42!"));

    char sentence[] = "hey, how are you? 42WORds forty-two; fifty+one";
    my_strcapitalize(sentence);
    CHECK(my_streq(sentence, "Hey, How Are You? 42words Forty-Two; Fifty+One"));

    char empty[] = "";
    my_strcapitalize(empty);
    CHECK(my_streq(empty, ""));

    my_strupcase(NULL);
    my_strlowcase(NULL);
    my_strcapitalize(NULL);
}

static bool is_vowel(char c)
{
    return my_str_count_char("aeiouAEIOU", c) > 0;
}

static void test_str_is(void)
{
    CHECK(my_str_isnum("12345"));
    CHECK(!my_str_isnum("12a45"));
    CHECK(!my_str_isnum("-42"));          // digits only, no sign
    CHECK(!my_str_isnum(""));             // empty is rejected
    CHECK(!my_str_isnum(NULL));

    CHECK(my_str_isalpha("abcXYZ"));
    CHECK(!my_str_isalpha("abc1"));
    CHECK(my_str_islower("abc"));
    CHECK(!my_str_islower("abC"));
    CHECK(my_str_isupper("ABC"));
    CHECK(!my_str_isupper("ABc"));

    CHECK(my_str_isprintable("Hello, World! ~"));
    CHECK(!my_str_isprintable("line\n"));
    CHECK(!my_str_isprintable("\xE9"));   // not ASCII

    CHECK(my_str_all("aeiou", is_vowel));
    CHECK(!my_str_all("abc", is_vowel));
    CHECK(!my_str_all("abc", NULL));
}

static void test_count(void)
{
    CHECK(my_str_count_char("banana", 'a') == 3);
    CHECK(my_str_count_char("banana", 'x') == 0);
    CHECK(my_str_count_char("banana", '\0') == 0);
    CHECK(my_str_count_char(NULL, 'a') == 0);

    CHECK(my_str_count_char_nocase("Banana", 'b') == 1);
    CHECK(my_str_count_char_nocase("aAaA", 'A') == 4);

    // Regression: the old version also counted 'A' when counting '!'
    CHECK(my_str_count_char_nocase("Hi! All!", '!') == 2);

    CHECK(my_str_count_if("Hello, World 42!", my_isalpha) == 10);
    CHECK(my_str_count_if("Hello, World 42!", my_isdigit) == 2);
    CHECK(my_str_count_if(NULL, my_isalpha) == 0);
    CHECK(my_str_count_if("abc", NULL) == 0);
}

int main(void)
{
    test_strlen();
    test_strcmp();
    test_strlcpy();
    test_strlcat();
    test_strdup();
    test_strstr();
    test_revstr();
    test_case();
    test_str_is();
    test_count();

    if (failures > 0) {
        fprintf(stderr, "%d test(s) failed\n", failures);
        return EXIT_FAILURE;
    }
    printf("All tests passed\n");
    return EXIT_SUCCESS;
}