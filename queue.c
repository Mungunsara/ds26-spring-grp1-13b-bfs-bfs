
#include "DS.h"

/* Queue-д элемент нэмэх */
void q_push(Queue *p, int x)
{
    Elm *new_node = (Elm *)malloc(sizeof(Elm));

    new_node->x = x;
    new_node->next = NULL;

    if (p->tail == NULL) {
        p->head = new_node;
        p->tail = new_node;
    } else {
        p->tail->next = new_node;
        p->tail = new_node;
    }

    p->len++;
}

/* Queue-ээс эхний элемент гаргах */
void q_pop(Queue *p)
{
    if (p->head == NULL)
        return;

    Elm *temp = p->head;

    p->head = p->head->next;

    if (p->head == NULL)
        p->tail = NULL;

    free(temp);
    p->len--;
}

/* Queue хэвлэх */
void q_print(Queue *p)
{
    Elm *cur = p->head;

    while (cur != NULL) {
        printf("%d\n", cur->x);
        cur = cur->next;
    }
}
