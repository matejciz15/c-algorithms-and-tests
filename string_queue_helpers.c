#include <stdio.h>
#include <string.h>

void najdi_nejdelsi(char **pole, size_t n, char **vysledek_out)
{
    if (n == 0)
    {
        *vysledek_out = NULL;
        return;
    }

    char *nejdelsi = pole[0];
    size_t max_delka = strlen(pole[0]);

    for (size_t i = 1; i < n; i++)
    {
        size_t delka = strlen(pole[i]);
        if (delka > max_delka)
        {
            max_delka = delka;
            nejdelsi = pole[i];
        }
    }

    *vysledek_out = nejdelsi;
}

void prohod(char **a, char **b)
{
    char *tmp = *a;
    *a = *b;
    *b = tmp;
}

void dej_na_zacatek(char **pole, size_t n, size_t idx)
{
    if (idx < n)
    {
        prohod(&pole[idx], &pole[0]);
    }
}

int main(void)
{
    char *fronta[] = {"faktura.pdf", "diplomka_final.pdf", "listek.pdf", "smlouva.pdf"};
    size_t n = sizeof(fronta) / sizeof(fronta[0]);

    dej_na_zacatek(fronta, n, 3);

    for (size_t i = 0; i < n; i++)
    {
        printf("%s\n", fronta[i]);
    }

    char *nejdelsi = NULL;
    najdi_nejdelsi(fronta, n, &nejdelsi);

    if (nejdelsi != NULL)
    {
        printf("Nejdelsi: %s\n", nejdelsi);
    }

    return 0;
}
