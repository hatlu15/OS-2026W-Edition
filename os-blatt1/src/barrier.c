#include "barrier.h"
#include "common/common.h"

void barrier_init(barrier_t *b, long participants)
{
    if (participants <= 0)
        die("barrier_init: Teilnehmerzahl muss positiv sein");
    b->participants = participants;
    PT_CHECK(pthread_mutex_init(&b->lock, NULL));
    PT_CHECK(pthread_cond_init(&b->cond, NULL));
    /* TODO: weitere Felder */
}

void barrier_wait(barrier_t *b)
{
    (void)b;
    /* TODO: Runden sicher trennen, auch wenn schnelle Threads erneut eintreffen */
}

void barrier_destroy(barrier_t *b)
{
    PT_CHECK(pthread_cond_destroy(&b->cond));
    PT_CHECK(pthread_mutex_destroy(&b->lock));
}
