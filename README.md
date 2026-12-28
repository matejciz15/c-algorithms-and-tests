# C Algorithms & Testing Practice

Sbírka menších cvičných programů v jazyce C11 zaměřených na:
- dynamickou správu paměti (`malloc`, `realloc`, `free`) bez memory leaků,
- práci s ukazateli a spojovými seznamy (včetně techniky `pointer-to-pointer`),
- jednoduché stavové automaty při zpracování řetězců,
- validaci vstupů a ošetřování hraničních stavů (edge cases),
- rekurzi a jednoduché automatizované testy pomocí `assert`.

## Přehled souborů
- `merge_k_sorted_lists.c` – Sloučení pole neklesajících spojových seznamů do jednoho seřazeného seznamu s validací vstupů (prázdné/neseřazené vstupy) a testy přes `assert`.
- `filter_even_list.c` – Kopírování sudých prvků z jednosměrného spojového seznamu včetně testů na prázdný seznam a okrajové případy.
- `collect_evens_rec.c` – Rekurzivní sběr sudých čísel do dynamicky rozšiřitelného pole s testy přes `assert`.
- `signal_block_parser.c` – Jednoduchý stavový automat pro vyhledávání souvislých bloků v řetězci včetně ošetření hraničního stavu na konci vstupu.
- `string_queue_helpers.c` – Práce s polem řetězců přes dvojité ukazatele (`char **`), výstupní parametr funkce a bezpečné prohazování prvků.
- `add_linked_list_numbers.c` – Sčítání nezáporných čísel uložených jako spojový seznam číslic s validací vstupu (zákaz úvodních nul a neplatných znaků) a testy přes `assert`.
- `board_diagonal_moves.c` – Výpočet možných diagonálních tahů na 2D mřížce pomocí směrových vektorů (`dr`/`dc`) s validací souřadnic a kolizí.


## Kompilace a spuštění
Programy jsou psané a testované s přísnými překladačovými přepínači a sanitizéry paměti:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -fsanitize=address,undefined -g merge_k_sorted_lists.c -o merge_k_sorted_lists
./merge_k_sorted_lists
