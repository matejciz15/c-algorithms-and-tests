#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char ean[101];
    int count;
} Item;

int cmp_item(const void *a, const void *b)
{
    const Item *item_a = (const Item *)a;
    const Item *item_b = (const Item *)b;

    return strcmp(item_a->ean, item_b->ean);
}

int find_stock_count(const Item *items, size_t n, const char *target_ean)
{
    if (items == NULL || n == 0 || target_ean == NULL)
    {
        return -1;
    }

    Item key;
    strncpy(key.ean, target_ean, sizeof(key.ean) - 1);
    key.ean[sizeof(key.ean) - 1] = '\0';

    const Item *found = (const Item *)bsearch(&key, items, n, sizeof(Item), cmp_item);

    if (found == NULL)
    {
        return -1;
    }

    return found->count;
}

int main(void)
{
    Item stock[] = {
        {"1111111111111", 5},
        {"2222222222222", 12},
        {"3333333333333", 0},
        {"4444444444444", 34}
    };
    size_t n = sizeof(stock) / sizeof(stock[0]);

    assert(find_stock_count(stock, n, "2222222222222") == 12);
    assert(find_stock_count(stock, n, "3333333333333") == 0);
    assert(find_stock_count(stock, n, "9999999999999") == -1);
    assert(find_stock_count(NULL, n, "1111111111111") == -1);
    assert(find_stock_count(stock, 0, "1111111111111") == -1);

    printf("OK: all bsearch inventory tests passed.\n");
    return 0;
}
