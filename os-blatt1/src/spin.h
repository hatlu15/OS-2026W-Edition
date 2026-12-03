/*
 * spin.h - Spinlock und Spin Barrier mit C11-Atomics (Aufgabe 5)
 * Keine Mutexe, keine Bedingungsvariablen, keine blockierenden atomaren Warteoperationen.
 */
#ifndef SPIN_H
#define SPIN_H

#include <stdatomic.h>

typedef struct {
    atomic_int locked;   /* TODO: ggf. anderer Typ, z. B. atomic_flag */
} spin_lock_t;

void spinlock_init(spin_lock_t *l);
void spinlock_lock(spin_lock_t *l);
void spinlock_unlock(spin_lock_t *l);

typedef struct {
    long participants;
    /* TODO: atomare Zähler / Rundenkennung */
} spin_barrier_t;

void spin_barrier_init(spin_barrier_t *b, long participants);
void spin_barrier_wait(spin_barrier_t *b);
void spin_barrier_destroy(spin_barrier_t *b);

#endif
