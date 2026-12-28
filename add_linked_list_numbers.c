#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct DigitNode
{
    struct DigitNode *next;
    char digit;
} DigitNode;

void free_list(DigitNode *head)
{
    while (head != NULL)
    {
        DigitNode *tmp = head->next;
        free(head);
        head = tmp;
    }
}

DigitNode *create_node(char digit, DigitNode *next)
{
    DigitNode *node = malloc(sizeof(*node));
    assert(node != NULL);
    node->digit = digit;
    node->next = next;
    return node;
}

int is_valid_number(const DigitNode *head)
{
    if (head == NULL)
    {
        return 0;
    }

    const DigitNode *curr = head;

    while (curr != NULL)
    {
        if (curr->digit < '0' || curr->digit > '9')
        {
            return 0;
        }

        // Nejvýznamnější cifra (na konci seznamu) nesmí být u víceciferného čísla '0'
        if (curr->next == NULL && curr != head && curr->digit == '0')
        {
            return 0;
        }

        curr = curr->next;
    }

    return 1;
}

DigitNode *add_numbers(const DigitNode *a, const DigitNode *b)
{
    if (is_valid_number(a) == 0 || is_valid_number(b) == 0)
    {
        return NULL;
    }

    DigitNode *head = NULL;
    DigitNode **tail = &head;
    int carry = 0;

    while (a != NULL || b != NULL || carry != 0)
    {
        int da = 0;
        if (a != NULL)
        {
            da = a->digit - '0';
            a = a->next;
        }

        int db = 0;
        if (b != NULL)
        {
            db = b->digit - '0';
            b = b->next;
        }

        int sum = da + db + carry;
        char ch = (char)('0' + (sum % 10));
        carry = sum / 10;

        DigitNode *node = create_node(ch, NULL);
        *tail = node;
        tail = &node->next;
    }

    return head;
}

int main(void)
{
    // Test 1: 847 + 265 = 1112 (uloženo pozpátku: jednotky jako první)
    DigitNode *a = create_node('7', create_node('4', create_node('8', NULL)));
    DigitNode *b = create_node('5', create_node('6', create_node('2', NULL)));
    DigitNode *res = add_numbers(a, b);
    assert(res != NULL);
    assert(res->digit == '2');
    assert(res->next->digit == '1');
    assert(res->next->next->digit == '1');
    assert(res->next->next->next->digit == '1');
    assert(res->next->next->next->next == NULL);
    free_list(a);
    free_list(b);
    free_list(res);

    // Test 2: neplatná cifra
    a = create_node('?', NULL);
    b = create_node('4', NULL);
    assert(add_numbers(a, b) == NULL);
    free_list(a);
    free_list(b);

    // Test 3: úvodní nula (na konci seznamu)
    a = create_node('3', create_node('0', NULL));
    b = create_node('1', NULL);
    assert(add_numbers(a, b) == NULL);
    free_list(a);
    free_list(b);

    // Test 4: 0 + 0 = 0
    a = create_node('0', NULL);
    b = create_node('0', NULL);
    res = add_numbers(a, b);
    assert(res != NULL && res->digit == '0' && res->next == NULL);
    free_list(a);
    free_list(b);
    free_list(res);

    printf("OK: all add_numbers tests passed.\n");
    return 0;
}
