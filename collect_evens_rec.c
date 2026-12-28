#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct
{
    int *data;
    size_t count;
    size_t capacity;
} IntArray;

int array_push(IntArray *arr, int value)
{
    if (arr->count == arr->capacity)
    {
        size_t new_cap = arr->capacity * 2;

        if (new_cap == 0)
        {
            new_cap = 2;
        }

        int *tmp = realloc(arr->data, new_cap * sizeof(int));

        if (tmp == NULL)
        {
            return 0;
        }

        arr->data = tmp;
        arr->capacity = new_cap;
    }

    arr->data[arr->count] = value;
    arr->count = arr->count + 1;
    return 1;
}

int collect_evens_rec(const int *input, size_t idx, size_t n, IntArray *out)
{
    if (idx == n)
    {
        return 1;
    }

    if (input[idx] % 2 == 0)
    {
        if (array_push(out, input[idx]) == 0)
        {
            return 0;
        }
    }

    return collect_evens_rec(input, idx + 1, n, out);
}

int collect_evens(const int *input, size_t n, IntArray *out)
{
    return collect_evens_rec(input, 0, n, out);
}

int main(void)
{
    int input[] = {1, 6, 9, 14, 0, -2};
    size_t n = sizeof(input) / sizeof(input[0]);

    IntArray res = {NULL, 0, 0};

    assert(collect_evens(input, n, &res) == 1);
    assert(res.count == 4);
    assert(res.data[0] == 6);
    assert(res.data[1] == 14);
    assert(res.data[2] == 0);
    assert(res.data[3] == -2);

    free(res.data);
    printf("OK: all collect_evens tests passed.\n");
    return 0;
}
