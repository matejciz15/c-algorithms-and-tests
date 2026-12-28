#include <stdio.h>

int main(void)
{
    static int history[1000000] = {0};
    static int visits[1000000] = {0};
    static int seen_at_query[1000000] = {0};
    int count = 0;
    int query_id = 0;
    char cmd = 0;

    printf("Pozadavky (+ id | ? from to):\n");

    while (1)
    {
        int read_count = scanf(" %c", &cmd);

        if (read_count == EOF)
        {
            break;
        }

        if (read_count != 1 || (cmd != '+' && cmd != '?'))
        {
            printf("Nespravny vstup.\n");
            return 1;
        }

        if (cmd == '+')
        {
            int id = 0;
            if (scanf("%d", &id) != 1 || id < 0 || id > 99999 || count >= 1000000)
            {
                printf("Nespravny vstup.\n");
                return 1;
            }

            history[count] = id;
            count++;
            visits[id]++;

            if (visits[id] == 1)
            {
                printf("> Prvni navsteva\n");
            }
            else
            {
                printf("> Navsteva #%d\n", visits[id]);
            }
        }
        else if (cmd == '?')
        {
            int from = 0;
            int to = 0;
            if (scanf("%d %d", &from, &to) != 2 || from < 0 || to >= count || from > to)
            {
                printf("Nespravny vstup.\n");
                return 1;
            }

            query_id++;
            int unique = 0;

            for (int i = from; i <= to; i++)
            {
                int current_id = history[i];

                // Generacni citac: vyhneme se nulovani celeho pole pred kazdym dotazem
                if (seen_at_query[current_id] != query_id)
                {
                    seen_at_query[current_id] = query_id;
                    unique++;
                }
            }

            printf("> %d / %d\n", unique, to - from + 1);
        }
    }

    return 0;
}
