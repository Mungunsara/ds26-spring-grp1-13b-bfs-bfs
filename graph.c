#include "DS.h"

/*
  Графыг эхлүүлэх
*/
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

/*
  BFS алгоритм
*/
void gr_bfs(Graph *g, int s, int pi[])
{
    int *visited = calloc(g->n + 1, sizeof(int));
    int *queue = malloc((g->n + 1) * sizeof(int));

    int front = 0, rear = 0;
    int u, v, i;
    Elm *p;

    for (i = 1; i <= g->n; i++)
        pi[i] = -1;

    visited[s] = 1;
    queue[rear++] = s;

    while (front < rear) {
        u = queue[front++];

        for (p = g->adj[u].head; p != NULL; p = p->next) {
            v = p->x;

            if (!visited[v]) {
                visited[v] = 1;
                pi[v] = u;
                queue[rear++] = v;
            }
        }
    }

    free(visited);
    free(queue);
}

/*
  Хамгийн богино зам хэвлэх
*/
void gr_print_path(int pi[], int s, int t)
{
    Stack st;
    st.len = 0;
    st.top = NULL;

    int current = t;

    if (s != t && pi[t] == -1) {
        printf("-1\n");
        return;
    }

    while (current != -1) {
        s_push(&st, current);

        if (current == s)
            break;

        current = pi[current];
    }

    if (current != s) {
        printf("-1\n");
        return;
    }

    printf("%d\n", st.len);

    while (st.len > 0) {
        int x = s_pop(&st);
        printf("%d", x);

        if (st.len > 0)
            printf(" ");
    }

    printf("\n");
}

/*
  Чиглэлгүй ирмэг нэмэх
*/
void gr_add_edge(Graph *g, int x, int y)
{
    l_push_back(&g->adj[x], y);
    l_push_back(&g->adj[y], x);

    g->m++;
}
