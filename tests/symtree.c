/* symtree.c — Verifica si un árbol binario es simétrico (espejo de sí mismo)
   Árbol representado con array estático (simulación de nodos).

   Árbol simétrico de ejemplo:
           1
          / \
         2   2
        / \ / \
       3  4 4  3

   Árbol NO simétrico:
           1
          / \
         2   2
          \   \
           3   3
*/

typedef int bool;
#define true  1
#define false 0
#define NULL  ((void*)0)

/* Nodo del árbol */
typedef struct Node {
    int val;
    int left;   /* índice en pool[], -1 = null */
    int right;
} Node;

/* Pool de nodos estático */
static Node pool[16];
static int  pool_size = 0;

static int new_node(int val, int left, int right) {
    int idx = pool_size++;
    pool[idx].val   = val;
    pool[idx].left  = left;
    pool[idx].right = right;
    return idx;
}

/* is_mirror(l, r): ¿son l y r espejo el uno del otro? */
static bool is_mirror(int l, int r) {
    if (l == -1 && r == -1) return true;
    if (l == -1 || r == -1) return false;
    return (pool[l].val == pool[r].val)
        && is_mirror(pool[l].left,  pool[r].right)
        && is_mirror(pool[l].right, pool[r].left);
}

static bool is_symmetric(int root) {
    if (root == -1) return true;
    return is_mirror(pool[root].left, pool[root].right);
}

void main(void) {
    int result = 0;  /* 0=OK, errores acumulados */

    /* ── Test 1: árbol simétrico ────────────────────────────────────────── */
    pool_size = 0;
    int n3a = new_node(3, -1, -1);
    int n4a = new_node(4, -1, -1);
    int n4b = new_node(4, -1, -1);
    int n3b = new_node(3, -1, -1);
    int n2a = new_node(2, n3a, n4a);
    int n2b = new_node(2, n4b, n3b);
    int root1 = new_node(1, n2a, n2b);

    if (!is_symmetric(root1)) result++;   /* debe ser simétrico */

    /* ── Test 2: árbol NO simétrico ─────────────────────────────────────── */
    pool_size = 0;
    int m3a = new_node(3, -1, -1);
    int m3b = new_node(3, -1, -1);
    int m2a = new_node(2, -1, m3a);   /* solo hijo derecho */
    int m2b = new_node(2, -1, m3b);   /* solo hijo derecho */
    int root2 = new_node(1, m2a, m2b);

    if (is_symmetric(root2)) result++;    /* NO debe ser simétrico */

    /* ── Test 3: árbol de un solo nodo ──────────────────────────────────── */
    pool_size = 0;
    int root3 = new_node(1, -1, -1);
    if (!is_symmetric(root3)) result++;  /* sí es simétrico */

    /* ── Test 4: árbol vacío ────────────────────────────────────────────── */
    if (!is_symmetric(-1)) result++;     /* sí es simétrico */

    register int r asm("x31") = result;
    asm volatile("ebreak" :: "r"(r));
    while (1) {}
}
