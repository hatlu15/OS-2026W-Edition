/*
 * Aufgabe 2 - Beschränkter Puffer (FIFO, mehrere Produzenten/Konsumenten)
 *
 * Aufruf: a2_buffer -c <Kapazität> -p <Produzenten> -k <Konsumenten> -n <Elemente pro Produzent>
 *
 * Elementkennung: z. B. producer_id * n + laufende Nummer, damit jede ID eindeutig ist.
 * Prüfung: Jede ID wird genau einmal entnommen (Zähl-Array über alle IDs).
 */
#define _POSIX_C_SOURCE 200809L
#include "common/common.h"

#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

/* ---- Puffer ----------------------------------------------------------- */

typedef struct {
    long *slots;
    long capacity;
    /* TODO: Kopf/Ende/Füllstand, Mutex, Bedingungsvariablen, closed-Flag */
} bbuf;

static void bbuf_init(bbuf *b, long capacity)
{
    b->slots = xmalloc((size_t)capacity * sizeof *b->slots);
    b->capacity = capacity;
    /* TODO */
}

static void bbuf_destroy(bbuf *b)
{
    /* TODO */
    free(b->slots);
}

/* Liefert true bei Erfolg. Verhalten nach dem Schließen: TODO festlegen und im Bericht begründen. */
static bool bbuf_put(bbuf *b, long item)
{
    (void)b; (void)item;
    /* TODO */
    return false;
}

/* Liefert true und *out, oder false, wenn geschlossen und leer. */
static bool bbuf_get(bbuf *b, long *out)
{
    (void)b; (void)out;
    /* TODO */
    return false;
}

static void bbuf_close(bbuf *b)
{
    (void)b;
    /* TODO */
}

/* ---- Threads ---------------------------------------------------------- */

typedef struct {
    long id;
    long n;
    bbuf *buf;
    long *seen;   /* Zähler pro Element-ID (Zugriff muss korrekt synchronisiert sein!) */
} thread_arg;

static void *producer(void *p)
{
    thread_arg *a = p;
    (void)a;
    /* TODO: n Elemente mit eindeutigen IDs einfügen */
    return NULL;
}

static void *consumer(void *p)
{
    thread_arg *a = p;
    (void)a;
    /* TODO: entnehmen bis bbuf_get false liefert; Entnahme protokollieren */
    return NULL;
}

/* ---- main ------------------------------------------------------------- */

int main(int argc, char **argv)
{
    long cap = 1, prod = 2, cons = 2, n = 10000;

    int opt;
    while ((opt = getopt(argc, argv, "c:p:k:n:")) != -1) {
        switch (opt) {
        case 'c': cap = parse_long(optarg, 1, "Kapazität"); break;
        case 'p': prod = parse_long(optarg, 1, "Produzenten"); break;
        case 'k': cons = parse_long(optarg, 1, "Konsumenten"); break;
        case 'n': n = parse_long(optarg, 0, "n"); break;
        default:
            fprintf(stderr, "Aufruf: %s -c cap -p prod -k cons -n items\n", argv[0]);
            return EXIT_FAILURE;
        }
    }

    bbuf buf;
    bbuf_init(&buf, cap);
    long total = prod * n;
    long *seen = xcalloc((size_t)total, sizeof *seen);

    pthread_t *pt = xmalloc((size_t)prod * sizeof *pt);
    pthread_t *ct = xmalloc((size_t)cons * sizeof *ct);
    thread_arg *pa = xcalloc((size_t)prod, sizeof *pa);
    thread_arg *ca = xcalloc((size_t)cons, sizeof *ca);

    timer_snapshot t0 = timer_now();
    for (long i = 0; i < cons; i++) {
        ca[i] = (thread_arg){ .id = i, .n = n, .buf = &buf, .seen = seen };
        PT_CHECK(pthread_create(&ct[i], NULL, consumer, &ca[i]));
    }
    for (long i = 0; i < prod; i++) {
        pa[i] = (thread_arg){ .id = i, .n = n, .buf = &buf, .seen = seen };
        PT_CHECK(pthread_create(&pt[i], NULL, producer, &pa[i]));
    }
    for (long i = 0; i < prod; i++)
        PT_CHECK(pthread_join(pt[i], NULL));
    bbuf_close(&buf);
    for (long i = 0; i < cons; i++)
        PT_CHECK(pthread_join(ct[i], NULL));
    timer_snapshot t1 = timer_now();

    /* Prüfung: jedes Element genau einmal */
    long missing = 0, duplicate = 0;
    for (long i = 0; i < total; i++) {
        if (seen[i] == 0) missing++;
        else if (seen[i] > 1) duplicate++;
    }

    bbuf_destroy(&buf);
    free(seen); free(pt); free(ct); free(pa); free(ca);

    int ok = missing == 0 && duplicate == 0;
    result_begin();
    result_kv_str("task", "a2");
    result_kv_long("capacity", cap);
    result_kv_long("producers", prod);
    result_kv_long("consumers", cons);
    result_kv_long("items", total);
    result_kv_long("missing", missing);
    result_kv_long("duplicate", duplicate);
    result_kv_long("ok", ok);
    result_kv_double("wall_s", timer_wall_s(t0, t1));
    result_kv_double("cpu_s", timer_cpu_s(t0, t1));
    result_end();
    return ok ? EXIT_SUCCESS : 2;
}
