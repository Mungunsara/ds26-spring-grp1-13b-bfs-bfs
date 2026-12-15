#include "DS.h"

/* Төгсгөлд элемент нэмэх */
void l_push_back(List *p, int x)
{
    Elm *node = (Elm *)malloc(sizeof(Elm));
    node->x = x;
    node->next = NULL;

    if (p->head == NULL) {
        p->head = p->tail = node;
    } else {
        p->tail->next = node;
        p->tail = node;
    }

    p->len++;
}

/* Эхэнд элемент нэмэх */
void l_push_front(List *p, int x)
{
    Elm *node = (Elm *)malloc(sizeof(Elm));
    node->x = x;
    node->next = p->head;

    p->head = node;

    if (p->tail == NULL)
        p->tail = node;

    p->len++;
}

/* Заасан байрлалд нэмэх */
void l_insert(List *p, int x, int pos)
{
    if (pos <= 0) {
        l_push_front(p, x);
        return;
    }

    if (pos >= p->len) {
        l_push_back(p, x);
        return;
    }

    Elm *cur = p->head;

    for (int i = 0; i < pos - 1; i++)
        cur = cur->next;

    Elm *node = (Elm *)malloc(sizeof(Elm));
    node->x = x;
    node->next = cur->next;
    cur->next = node;

    p->len++;
}

/* Эхний элемент устгах */
void l_pop_front(List *p)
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

/* Сүүлийн элемент устгах */
void l_pop_back(List *p)
{
    if (p->head == NULL)
        return;

    if (p->head == p->tail) {
        free(p->head);
        p->head = p->tail = NULL;
    } else {
        Elm *cur = p->head;

        while (cur->next != p->tail)
            cur = cur->next;

        free(p->tail);
        p->tail = cur;
        p->tail->next = NULL;
    }

    p->len--;
}

/* Заасан байрлалаас устгах */
void l_erase(List *p, int pos)
{
    if (pos < 0 || pos >= p->len)
        return;

    if (pos == 0) {
        l_pop_front(p);
        return;
    }

    Elm *cur = p->head;

    for (int i = 0; i < pos - 1; i++)
        cur = cur->next;

    Elm *temp = cur->next;
    cur->next = temp->next;

    if (temp == p->tail)
        p->tail = cur;

    free(temp);
    p->len--;
}

/* Жагсаалт хэвлэх */
void l_print(List *p)
{
    Elm *cur = p->head;

    while (cur != NULL) {
        printf("%d\n", cur->x);
        cur = cur->next;
    }
}

/* Элемент хайх */
Elm *l_search(List *p, int x)
{
    Elm *cur = p->head;

    while (cur != NULL) {
        if (cur->x == x)
            return cur;

        cur = cur->next;
    }

    return NULL;
}
