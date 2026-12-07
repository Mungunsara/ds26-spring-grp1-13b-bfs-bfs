#include "DS.h"
#include <stdio.h>
#include <stdlib.h>

/* Хөрш оройнуудыг өсөх дарааллаар эрэмбэлэх */
int compare(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

void sort_adj(List *list)
{
    if (list->len <= 1)
        return;

    int n = list->len;
    int *arr = malloc(sizeof(int) * n);

    Elm *p = list->head;
    int k = 0;

    while (p != NULL) {
        arr[k++] = p->x;
        p = p->next;
    }

    qsort(arr, n, sizeof(int), compare);

    p = list->head;
    k = 0;

    while (p != NULL) {
        p->x = arr[k++];
        p = p->next;
    }

    free(arr);
}

/* 1. Ирмэг нэмэх */
void gr_add_edge(Graph *g, int x, int y)
{
    l_push_back(&g->adj[x], y);
    l_push_back(&g->adj[y], x);

    g->m++;
}

/* 2. BFS алгоритм */
void gr_bfs(Graph *g, int s, int pi[])
{
    int n = g->n;

    int *visited = calloc(n + 1, sizeof(int));

    int i;

    for (i = 1; i <= n; i++) {
        pi[i] = -1;
    }

    /* Хөршүүдийг өсөх дарааллаар эрэмбэлнэ */
    for (i = 1; i <= n; i++) {
        sort_adj(&g->adj[i]);
    }

    Queue q;
    q.head = NULL;
    q.tail = NULL;
    q.len = 0;

    visited[s] = 1;

    q_push(&q, s);

    while (q.len > 0) {
        int u = q.head->x;
        q_pop(&q);

        Elm *p;

        for (p = g->adj[u].head; p != NULL; p = p->next) {
            int v = p->x;

            if (!visited[v]) {
                visited[v] = 1;
                pi[v] = u;

                q_push(&q, v);
            }
        }
    }

    free(visited);
}

/* 3. Хамгийн богино зам хэвлэх */
void gr_print_path(int pi[], int s, int t)
{
    if (s != t && pi[t] == -1) {
        printf("-1\n");
        return;
    }

    Stack st;
    st.top = NULL;
    st.len = 0;

    int v = t;
    int count = 0;

    /* t-ээс s хүртэл замыг стаканд хийнэ */
    while (v != -1) {
        s_push(&st, v);
        count++;

        if (v == s)
            break;

        v = pi[v];
    }

    if (v == -1) {
        printf("-1\n");
        while (st.len > 0)
            s_pop(&st);
        return;
    }

    printf("%d\n", count);

    /* Стаканаас гаргахдаа s-ээс t хүртэл хэвлэнэ */
    while (st.len > 0) {
        printf("%d", st.top->x);
        s_pop(&st);

        if (st.len > 0)
            printf(" ");
    }

    printf("\n");
}
