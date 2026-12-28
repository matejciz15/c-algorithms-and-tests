#include <stdio.h>
#include <stddef.h>

int can_divide(const int *values, size_t n, size_t pos, long long *piles, long long target, long long *calls)
{
    (*calls)++;

    if (pos == n)
    {
        return (piles[0] == target && piles[1] == target);
    }

    for (int i = 0; i < 3; i++)
    {
        // Pruning 1: prekroceni ciloveho podilu
        if (piles[i] + values[pos] > target)
        {
            continue;
        }

        piles[i] += values[pos];

        if (can_divide(values, n, pos + 1, piles, target, calls) == 1)
        {
            return 1;
        }

        // Backtracking
        piles[i] -= values[pos];

        // Pruning 2: symetrie prazdnych hromadek
        if (piles[i] == 0)
        {
            break;
        }
    }

    return 0;
}

int main(void)
{
    int values[] = {10, 20, 30, 14, 16};
    size_t n = sizeof(values) / sizeof(values[0]);
    long long piles[3] = {0, 0, 0};
    long long calls = 0;

    long long total_sum = 0;
    for (size_t i = 0; i < n; i++)
    {
        total_sum += values[i];
    }

    if (total_sum % 3 != 0)
    {
        printf("Nelze rozdelit (soucet %lld neni delitelny 3).\n", total_sum);
        return 0;
    }

    long long target = total_sum / 3;

    if (can_divide(values, n, 0, piles, target, &calls) == 1)
    {
        printf("Lze rozdelit (kazda cast ma %lld). Pocet volani: %lld\n", target, calls);
    }
    else
    {
        printf("Nelze rozdelit. Pocet volani: %lld\n", calls);
    }

    return 0;
}
