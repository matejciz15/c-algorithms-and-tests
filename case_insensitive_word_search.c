#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int compare_words(const char *w1, size_t len1, const char *w2, size_t len2)
{
    if (len1 != len2)
    {
        return 0;
    }

    for (size_t i = 0; i < len1; i++)
    {
        if (tolower((unsigned char)w1[i]) != tolower((unsigned char)w2[i]))
        {
            return 0;
        }
    }

    return 1;
}

int contains_word(const char *s, const char *target, size_t target_len)
{
    if (s == NULL || target == NULL || target_len == 0)
    {
        return 0;
    }

    size_t i = 0;

    while (s[i] != '\0')
    {
        while (s[i] != '\0' && isalpha((unsigned char)s[i]) == 0)
        {
            i++;
        }

        if (s[i] == '\0')
        {
            break;
        }

        size_t start = i;

        while (s[i] != '\0' && isalpha((unsigned char)s[i]) != 0)
        {
            i++;
        }

        size_t end = i;

        if (compare_words(s + start, end - start, target, target_len) == 1)
        {
            return 1;
        }
    }

    return 0;
}

int main(void)
{
    assert(contains_word("Hello, World! Test.", "world", 5) == 1);
    assert(contains_word("Testing frameworks in C", "test", 4) == 0);
    assert(contains_word("   ...   ", "a", 1) == 0);
    assert(contains_word("Banka-PPF!", "ppf", 3) == 1);

    printf("OK: all word search tests passed.\n");
    return 0;
}
