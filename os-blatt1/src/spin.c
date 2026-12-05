#include "spin.h"
#include "common/common.h"

void spinlock_init(spin_lock_t *l)
{
    atomic_init(&l->locked, 0);
}

void spinlock_lock(spin_lock_t *l)
{
    while(atomic_exchange(&l->locked, 1) == 1)
        ;
}

void spinlock_unlock(spin_lock_t *l)
{
    atomic_store(&l->locked, 0);
}

void spin_barrier_init(spin_barrier_t *b, long participants)
{
    if (participants <= 0)
        die("spin_barrier_init: Teilnehmerzahl muss positiv sein");
    b->participants = participants;
    /* TODO */
}

void spin_barrier_wait(spin_barrier_t *b)
{
    (void)b;
    /* TODO: aktives Warten, Runden sicher trennen */
}

void spin_barrier_destroy(spin_barrier_t *b)
{
    (void)b;
}
