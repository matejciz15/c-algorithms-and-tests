#include <stdio.h>

void analyzuj_signal(const char *s)
{
    int v_bloku = 0;
    int startovni_index = -1;
    int cislo_bloku = 0;
    int i = 0;

    for (i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == '#' && v_bloku == 0)
        {
            v_bloku = 1;
            startovni_index = i;
        }
        else if (s[i] != '#' && v_bloku == 1)
        {
            cislo_bloku = cislo_bloku + 1;
            int delka = i - startovni_index;
            printf("Blok %d: start=%d, delka=%d\n", cislo_bloku, startovni_index, delka);
            v_bloku = 0;
        }
    }

    // Hranicni pripad: retezec konci uvnitr bloku '#'
    if (v_bloku == 1)
    {
        cislo_bloku = cislo_bloku + 1;
        int delka = i - startovni_index;
        printf("Blok %d: start=%d, delka=%d\n", cislo_bloku, startovni_index, delka);
    }

    printf("Celkem bloku: %d\n", cislo_bloku);
}

int main(void)
{
    const char *signal = "--###-##----#---####";
    analyzuj_signal(signal);
    return 0;
}
