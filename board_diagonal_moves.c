#include <stdio.h>

int main(void)
{
    int n = 0;
    printf("Zadejte velikost hraci desky (1-26):\n");

    if (scanf("%d", &n) != 1 || n < 1 || n > 26)
    {
        printf("Nespravny vstup.\n");
        return 1;
    }

    char color = 0;
    char col_ch = 0;
    int row_num = 0;
    char board[26][26] = {0};

    while (1)
    {
        int read_count = scanf(" %c %c%d", &color, &col_ch, &row_num);

        if (read_count == EOF)
        {
            break;
        }

        int c = col_ch - 'a';
        int r = row_num - 1;

        if (read_count != 3 || (color != 'b' && color != 'w') || c < 0 || c >= n || r < 0 || r >= n)
        {
            printf("Nespravny vstup.\n");
            return 1;
        }

        if (board[r][c] != 0)
        {
            printf("Nespravny vstup.\n");
            return 1;
        }

        board[r][c] = color;
    }

    printf("Mozne diagonalni tahy:\n");

    const int dr[4] = {1, 1, -1, -1};
    const int dc[4] = {1, -1, 1, -1};

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (board[i][j] == 0)
            {
                continue;
            }

            int first = 1;

            for (int d = 0; d < 4; d++)
            {
                int ni = i + dr[d];
                int nj = j + dc[d];

                while (ni >= 0 && ni < n && nj >= 0 && nj < n)
                {
                    if (board[ni][nj] == board[i][j])
                    {
                        break;
                    }

                    if (first == 1)
                    {
                        printf("%c%d: ", 'a' + j, i + 1);
                        first = 0;
                    }
                    else
                    {
                        printf(", ");
                    }

                    printf("%c%d", 'a' + nj, ni + 1);

                    if (board[ni][nj] != 0)
                    {
                        printf(" x");
                        break;
                    }

                    ni = ni + dr[d];
                    nj = nj + dc[d];
                }
            }

            if (first == 0)
            {
                printf("\n");
            }
        }
    }

    return 0;
}
