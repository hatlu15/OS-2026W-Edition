#define _POSIX_C_SOURCE 200809L
#include "grid.h"
#include "common/common.h"

#include <math.h>
#include <pthread.h>

void grid_init(grid_t *g, long rows, long cols)
{
    if (rows < 3 || cols < 3)
        die("Gitter muss mindestens 3x3 sein");
    g->rows = rows;
    g->cols = cols;
    for (int k = 0; k < 2; k++)
        g->buf[k] = xcalloc((size_t)(rows * cols), sizeof(double));

    /* Beispiel-Randwerte (frei wählbar, aber in beiden Puffern identisch):
     * oberer Rand 100, übrige Ränder 0. */
    for (int k = 0; k < 2; k++)
        for (long c = 0; c < cols; c++)
            GRID_AT(g, k, 0, c) = 100.0;
}

void grid_free(grid_t *g)
{
    free(g->buf[0]);
    free(g->buf[1]);
}

int grid_run_sequential(grid_t *g, long iterations)
{
    (void)g; (void)iterations;
    /* TODO: Jacobi-Iteration, Puffer nach jeder Iteration tauschen */
    return 0;
}

/* ---- Parallel --------------------------------------------------------- */

typedef struct {
    long id;
    grid_t *g;
    const grid_params *p;
    const barrier_ops *bar;
    /* TODO: zugeteilter Zeilenbereich, Zeiger auf gemeinsamen Pufferindex, ... */
} grid_worker_arg;

static void *grid_worker(void *arg)
{
    grid_worker_arg *a = arg;
    (void)a;
    /* TODO pro Iteration:
     *   1. eigenen Bereich in den Zielpuffer rechnen (ggf. busy_work(extra_work))
     *   2. a->bar->wait(a->bar->impl)
     *   3. festgelegter Thread tauscht die Puffer
     *   4. a->bar->wait(a->bar->impl)
     * Auch Threads ohne Zeilen nehmen an beiden Barrieren teil. */
    return NULL;
}

int grid_run_parallel(grid_t *g, const grid_params *p, const barrier_ops *bar)
{
    pthread_t *tid = xmalloc((size_t)p->threads * sizeof *tid);
    grid_worker_arg *args = xcalloc((size_t)p->threads, sizeof *args);

    /* TODO: Zeilen aufteilen (gleichmäßig bzw. gemäß p->imbalance) */

    for (long i = 0; i < p->threads; i++) {
        args[i] = (grid_worker_arg){ .id = i, .g = g, .p = p, .bar = bar };
        PT_CHECK(pthread_create(&tid[i], NULL, grid_worker, &args[i]));
    }
    for (long i = 0; i < p->threads; i++)
        PT_CHECK(pthread_join(tid[i], NULL));

    free(tid);
    free(args);
    return 0; /* TODO: Index des Ergebnis-Puffers */
}

double grid_max_diff(const grid_t *a, int ka, const grid_t *b, int kb)
{
    double m = 0.0;
    for (long i = 0; i < a->rows * a->cols; i++) {
        double d = fabs(a->buf[ka][i] - b->buf[kb][i]);
        if (d > m) m = d;
    }
    return m;
}
