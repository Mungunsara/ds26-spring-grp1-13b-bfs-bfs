#include "DS.h"

/* Stack-д элемент нэмэх */
void s_push(Stack *p, int x)
{
    Elm *new_node = (Elm *)malloc(sizeof(Elm));

    new_node->x = x;
    new_node->next = p->top;

    p->top = new_node;
    p->len++;
}

/* Stack-аас элемент гаргах */
void s_pop(Stack *p)
{
    if (p->top == NULL)
        return;

    Elm *temp = p->top;

    p->top = p->top->next;

    free(temp);
    p->len--;
}

/* Stack хэвлэх */
void s_print(Stack *p)
{
    Elm *cur = p->top;

    while (cur != NULL) {
        printf("%d\n", cur->x);
        cur = cur->next;
    }
}
