#include "DS.h"

static int compare_int(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;

    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

/* Граф эхлүүлэх */
void gr_init_graph(Graph *g, int n)
{
    int i;

    g->adj = (List *)malloc(sizeof(List) * (n + 1));
    g->n = n;
    g->m = 0;

    for (i = 0; i <= n; i++) {
        g->adj[i].head = NULL;
        g->adj[i].tail = NULL;
        g->adj[i].len = 0;
    }
}

/* Ирмэг нэмэх */
void gr_add_edge(Graph *g, int x, int y)
{
    l_push_back(&g->adj[x], y);
    l_push_back(&g->adj[y], x);
    g->m++;
}

/* BFS */
void gr_bfs(Graph *g, int s, int pi[])
{
    int i;

    Queue q;
    q.head = NULL;
    q.tail = NULL;
    q.len = 0;

    for (i = 1; i <= g->n; i++)
        pi[i] = -1;

    pi[s] = 0;
    q_push(&q, s);

    while (q.len > 0) {
        int u = q.head->x;

        int len = g->adj[u].len;
        int *neighbors = NULL;

        if (len > 0) {
            neighbors = (int *)malloc(sizeof(int) * len);

            Elm *p = g->adj[u].head;
            for (i = 0; i < len; i++) {
                neighbors[i] = p->x;
                p = p->next;
            }

            qsort(neighbors, len, sizeof(int), compare_int);
        }

        q_pop(&q);

        for (i = 0; i < len; i++) {
            int v = neighbors[i];

            if (pi[v] == -1) {
                pi[v] = u;
                q_push(&q, v);
            }
        }

        free(neighbors);
    }
}

/* Хамгийн богино зам хэвлэх */
void gr_print_path(int pi[], int s, int t)
{
    Stack st;

    st.len = 0;
    st.top = NULL;

    int cur = t;
    int count = 0;

    while (cur != -1 && count <= 10000) {
        s_push(&st, cur);
        count++;

        if (cur == s)
            break;

        cur = pi[cur];
    }

    if (cur != s) {
        while (st.len > 0)
            s_pop(&st);

        printf("-1\n");
        return;
    }

    printf("%d\n", count);

    while (st.len > 0) {
        printf("%d", st.top->x);

        if (st.len > 1)
            printf(" ");

        s_pop(&st);
    }

    printf("\n");
}
