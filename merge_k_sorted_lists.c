#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct Node
{
    struct Node *next;
    int value;
} Node;

Node *create_node(int value, Node *next)
{
    Node *node = malloc(sizeof(*node));
    assert(node != NULL);
    node->value = value;
    node->next = next;
    return node;
}

void free_list(Node *head)
{
    while (head != NULL)
    {
        Node *tmp = head->next;
        free(head);
        head = tmp;
    }
}

Node *merge_sorted_lists(Node **lists, int count)
{
    // Validace vstupu: neplatne pole, prazdny seznam nebo neserazeny vstup
    if (lists == NULL || count <= 0)
    {
        return NULL;
    }

    for (int i = 0; i < count; i++)
    {
        if (lists[i] == NULL)
        {
            return NULL;
        }

        Node *p = lists[i];

        while (p->next != NULL)
        {
            if (p->next->value < p->value)
            {
                return NULL;
            }
            p = p->next;
        }
    }

    Node **curr = malloc((size_t)count * sizeof(*curr));
    assert(curr != NULL);

    for (int i = 0; i < count; i++)
    {
        curr[i] = lists[i];
    }

    Node *head = NULL;
    Node **tail = &head;

    while (1)
    {
        int min_idx = -1;

        for (int i = 0; i < count; i++)
        {
            if (curr[i] != NULL)
            {
                if (min_idx == -1 || curr[i]->value < curr[min_idx]->value)
                {
                    min_idx = i;
                }
            }
        }

        if (min_idx == -1)
        {
            break;
        }

        Node *node = create_node(curr[min_idx]->value, NULL);
        *tail = node;
        tail = &node->next;

        curr[min_idx] = curr[min_idx]->next;
    }

    free(curr);
    return head;
}

int main(void)
{
    // Test 1: validni slouceni 3 serazenych seznamu
    Node *a[3];
    a[0] = create_node(2, create_node(10, create_node(30, NULL)));
    a[1] = create_node(4, create_node(6, create_node(20, NULL)));
    a[2] = create_node(-5, create_node(25, NULL));

    Node *res = merge_sorted_lists(a, 3);
    int expected[] = {-5, 2, 4, 6, 10, 20, 25, 30};
    Node *t = res;

    for (int i = 0; i < 8; i++)
    {
        assert(t != NULL);
        assert(t->value == expected[i]);
        t = t->next;
    }
    assert(t == NULL);

    free_list(res);
    for (int i = 0; i < 3; i++)
    {
        free_list(a[i]);
    }

    // Test 2: neserazeny vstup (20 -> 5) musi vratit NULL
    Node *b[2];
    b[0] = create_node(1, create_node(8, NULL));
    b[1] = create_node(20, create_node(5, NULL));
    assert(merge_sorted_lists(b, 2) == NULL);
    free_list(b[0]);
    free_list(b[1]);

    // Test 3: prazdny seznam v poli musi vratit NULL
    Node *c[2];
    c[0] = create_node(1, NULL);
    c[1] = NULL;
    assert(merge_sorted_lists(c, 2) == NULL);
    free_list(c[0]);

    printf("OK: all merge_sorted_lists tests passed.\n");
    return 0;
}
