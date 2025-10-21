#include <stdio.h>
#include <stdlib.h>
#define vertex int

typedef struct node* link;
struct node {
    vertex w;
    link next;
};

struct graph {
    int V;
    int A;
    link* adj;
};

typedef struct graph* Graph;

static link NEWnode(vertex w, link next) {
    link a = (link)malloc(sizeof(struct node));
    a->w = w;
    a->next = next;
    return a;
}

Graph GRAPHinit(int V) {
    Graph G = (Graph)malloc(sizeof * G);
    G->V = V;
    G->A = 0;
    G->adj = (link *)malloc(V * sizeof(link));
    for (vertex v = 0; v < V; ++v)
        G->adj[v] = NULL;
    return G;
}

void GRAPHinsertArc(Graph G, vertex v, vertex w) {
    for (link a = G->adj[v]; a != NULL; a = a->next)
        if (a->w == w) return;
    G->adj[v] = NEWnode(w, G->adj[v]);
    G->A++;
}

int GRAPHisIsolated(Graph G, vertex v) {
    if (G->adj[v] != NULL)
        return 0;

    for (vertex u = 0; u < G->V; ++u) {
        for (link a = G->adj[u]; a != NULL; a = a->next) {
            if (a->w == v)
                return 0;
        }
    }
    return 1;
}

int GRAPHoutDeg(Graph G, vertex v) {
    int count = 0;
    for (link a = G->adj[v]; a != NULL; a = a->next)
        count++;
    return count;
}

int GRAPHinDeg(Graph G, vertex v) {
    int count = 0;
    for (vertex u = 0; u < G->V; ++u) {
        for (link a = G->adj[u]; a != NULL; a = a->next) {
            if (a->w == v)
                count++;
        }
    }
    return count;
}

int GRAPHadjacent(Graph G, vertex v, vertex w) {
    for (link a = G->adj[v]; a != NULL; a = a->next) {
        if (a->w == w)
            return 1;
    }
    return 0;
}

void GRAPHshow(Graph G) {
    for (vertex v = 0; v < G->V; ++v) {
        printf("%2d:", v);
        for (link a = G->adj[v]; a != NULL; a = a->next)
            printf(" %2d", a->w);
        printf("\n");
    }
}

void GRAPHdestroy(Graph G) {
    for (vertex v = 0; v < G->V; ++v) {
        link a = G->adj[v];
        while (a != NULL) {
            link next = a->next;
            free(a);
            a = next;
        }
    }
    free(G->adj);
    free(G);
}

void GRAPHremoveArc(Graph G, vertex v, vertex w) {
    link prev = NULL;
    link a = G->adj[v];

    while (a != NULL) {
        if (a->w == w) {
            if (prev == NULL)
                G->adj[v] = a->next;
            else
                prev->next = a->next;
            free(a);
            G->A--;
            return;
        }
        prev = a;
        a = a->next;
    }
}

int GRAPHundir(Graph G) {
    for (vertex v = 0; v < G->V; ++v) {
        for (link a = G->adj[v]; a != NULL; a = a->next) {
            vertex w = a->w;
            int found = 0;
            for (link b = G->adj[w]; b != NULL; b = b->next) {
                if (b->w == v) {
                    found = 1;
                    break;
                }
            }
            if (!found)
                return 0;
        }
    }
    return 1;
}

void UGRAPHinsertEdge(Graph G, vertex v, vertex w) {
    GRAPHinsertArc(G, v, w);
    GRAPHinsertArc(G, w, v);
}

void UGRAPHremoveEdge(Graph G, vertex v, vertex w) {
    GRAPHremoveArc(G, v, w);
    GRAPHremoveArc(G, w, v);
}

int UGRAPHdegrees(Graph G) {
    int maxDeg = 0;
    for (vertex v = 0; v < G->V; ++v) {
        int deg = GRAPHoutDeg(G, v);
        if (deg > maxDeg)
            maxDeg = deg;
    }
    return maxDeg;
}

int main() {
    Graph G = GRAPHinit(13);

    GRAPHinsertArc(G, 0, 3);
    GRAPHinsertArc(G, 0, 4);
    GRAPHinsertArc(G, 1, 5);
    GRAPHinsertArc(G, 2, 0);
    GRAPHinsertArc(G, 2, 7);
    GRAPHinsertArc(G, 3, 1);
    GRAPHinsertArc(G, 4, 2);
    GRAPHinsertArc(G, 5, 4);
    GRAPHinsertArc(G, 6, 2);
    GRAPHinsertArc(G, 7, 6);
    GRAPHinsertArc(G, 8, 5);
    GRAPHinsertArc(G, 9, 8);
    GRAPHinsertArc(G, 10, 9);

    printf("GRAFO ORIGINAL:\n");
    GRAPHshow(G);

    printf("\n1ra PRUEBA: Verificar vertices aislados\n");
    for (vertex v = 0; v < G->V; ++v) {
        if (GRAPHisIsolated(G, v))
            printf("Vertice %d es aislado\n", v);
    }

    printf("\n2da PRUEBA: Grados de entrada y salida\n");
    for (vertex v = 0; v < 7; ++v) {
        printf("Vertice %d: grado entrada = %d, grado salida = %d\n",
            v, GRAPHinDeg(G, v), GRAPHoutDeg(G, v));
    }

    printf("\n3RA PRUEBA: Verificar adyacencia\n");
    printf("0 es adyacente a 1? %s\n", GRAPHadjacent(G, 0, 1) ? "Si" : "No");
    printf("1 es adyacente a 0? %s\n", GRAPHadjacent(G, 1, 0) ? "Si" : "No");
    printf("0 es adyacente a 3? %s\n", GRAPHadjacent(G, 0, 3) ? "Si" : "No");

    printf("\n6TA PRUEBA: Eliminar arco 0-1\n");
    GRAPHremoveArc(G, 1, 5);
    GRAPHshow(G);

    printf("\n7MA PRUEBA 7: Es no dirigido?\n");
    printf("El grafo es no dirigido? %s\n", GRAPHundir(G) ? "Si" : "No");

    // Crear grafo no dirigido
    printf("\n8VA Y 10MA PRUEBA: Grafo no dirigido\n");
    Graph UG = GRAPHinit(5);
    UGRAPHinsertEdge(UG, 0, 1);
    UGRAPHinsertEdge(UG, 0, 3);
    UGRAPHinsertEdge(UG, 1, 2);
    UGRAPHinsertEdge(UG, 1, 3);
    UGRAPHinsertEdge(UG, 2, 3);
    UGRAPHinsertEdge(UG, 3, 4);

    printf("Grafo no dirigido:\n");
    GRAPHshow(UG);
    printf("Es no dirigido? %s\n", GRAPHundir(UG) ? "Si" : "No");
    printf("Grado maximo: %d\n", UGRAPHdegrees(UG));

    printf("\n9NA PRUEBA: Eliminar arista 3-4\n");
    UGRAPHremoveEdge(UG, 3, 4);
    GRAPHshow(UG);

    GRAPHdestroy(G);
    GRAPHdestroy(UG);

    return 0;
}