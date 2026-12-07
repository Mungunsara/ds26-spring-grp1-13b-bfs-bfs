#include "DS.h"
#include <stdio.h>
#include <stdlib.h>

int main()
{
    Graph G;
    int n, m, s, t;

    scanf("%d%d%d%d", &n, &m, &s, &t);

    gr_init_graph(&G, n);

    int x, y;

    for (int i = 0; i < m; i++) {
        scanf("%d%d", &x, &y);
        gr_add_edge(&G, x, y);
    }

    int *pi = malloc(sizeof(int) * (n + 1));

    gr_bfs(&G, s, pi);
    gr_print_path(pi, s, t);

    free(pi);

    return 0;
}
