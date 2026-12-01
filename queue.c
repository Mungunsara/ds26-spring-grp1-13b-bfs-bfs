
#include "DS.h"

/* Queue-д элемент нэмэх */
void q_push(Queue *p, int x)
{
    Elm *new = malloc(sizeof(Elm));

    new->x = x;
    new->next = NULL;

    if (p->tail == NULL) {
        p->head = new;
        p->tail = new;
    } else {
        p->tail->next = new;
        p->tail = new;
    }

    p->len++;
}

/* Queue-ийн эхний элементийг гаргах */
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
    Elm *current = p->head;

    while (current != NULL) {
        printf("%d\n", current->x);
        current = current->next;
    }
}
