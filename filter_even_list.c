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

Node *copy_even_nodes(const Node *src)
{
    Node *head = NULL;
    Node **tail = &head;
    const Node *curr = src;

    while (curr != NULL)
    {
        if (curr->value % 2 == 0)
        {
            Node *node = create_node(curr->value, NULL);
            *tail = node;
            tail = &node->next;
        }

        curr = curr->next;
    }

    return head;
}

int main(void)
{
    // Test 1: 5 -> 8 -> 12 -> 3 -> NULL  ==>  8 -> 12 -> NULL
    Node *src = create_node(5, create_node(8, create_node(12, create_node(3, NULL))));
    Node *res = copy_even_nodes(src);

    assert(res != NULL);
    assert(res->value == 8);
    assert(res->next != NULL);
    assert(res->next->value == 12);
    assert(res->next->next == NULL);

    free_list(src);
    free_list(res);

    // Test 2: prazdny seznam
    assert(copy_even_nodes(NULL) == NULL);

    // Test 3: pouze licha cisla
    Node *odd = create_node(1, create_node(7, create_node(9, NULL)));
    assert(copy_even_nodes(odd) == NULL);
    free_list(odd);

    printf("OK: all copy_even_nodes tests passed.\n");
    return 0;
}
