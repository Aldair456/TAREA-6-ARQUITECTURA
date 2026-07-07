/* quicksort.c — Quicksort en C bare-metal para RV32I
   Resultado: array ordenado en memoria, x31=0 si OK */

/* Sin stdlib: implementamos lo mínimo necesario */
typedef unsigned int uint32_t;
typedef int          int32_t;

static int arr[] = { 5, 3, 8, 1, 9, 2, 7, 4, 6, 0 };
#define N 10

static void swap(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}

static int partition(int *arr, int lo, int hi) {
    int pivot = arr[hi];
    int i = lo - 1;
    for (int j = lo; j < hi; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[hi]);
    return i + 1;
}

static void quicksort(int *arr, int lo, int hi) {
    if (lo < hi) {
        int p = partition(arr, lo, hi);
        quicksort(arr, lo, p - 1);
        quicksort(arr, p + 1, hi);
    }
}

/* Devuelve 0 si el array está ordenado */
static int check_sorted(int *a, int n) {
    for (int i = 0; i < n - 1; i++)
        if (a[i] > a[i + 1]) return 1;
    return 0;
}

void main(void) {
    quicksort(arr, 0, N - 1);

    /* x31 = resultado: 0=OK, 1=FAIL */
    register int result asm("x31") = check_sorted(arr, N);
    asm volatile("ebreak" :: "r"(result));

    /* loop infinito por si acaso */
    while (1) {}
}
