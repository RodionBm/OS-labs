// kernel/sem.c - kernel semaphores (Lab 13).
// A semaphore = a value + a spinlock + sleep/wakeup on its own channel.
#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "defs.h"
#include "sem.h"

struct sem sems[NSEM];

// helper: wait on a channel with the sem's spinlock released around sleep
// (xv6 here uses sleep_prepare()+sleep()).
static void
sleep_on(void *chan, struct spinlock *lk)
{
    sleep_prepare(chan);   // remember the channel, do not yet release the lock
    release(lk);           // release the spinlock before sleeping
    sleep();               // go to sleep; wakeup(chan) will wake us
    acquire(lk);           // re-acquire on return
}

void
sem_init_k(int id, int value)
{
    if (id < 0 || id >= NSEM || value < 0)
        return;
    struct sem *s = &sems[id];
    if (!s->used) {
        initlock(&s->lock, "sem");
        s->used = 1;
    }
    acquire(&s->lock);
    s->value = value;
    release(&s->lock);
}

int
sem_down_k(int id)
{
    if (id < 0 || id >= NSEM)
        return -1;
    struct sem *s = &sems[id];
    acquire(&s->lock);
    while (s->value == 0) {
        // block on this semaphore's channel
        sleep_on((void *)s, &s->lock);
    }
    s->value--;
    release(&s->lock);
    return 0;
}

int
sem_up_k(int id)
{
    if (id < 0 || id >= NSEM)
        return -1;
    struct sem *s = &sems[id];
    acquire(&s->lock);
    s->value++;
    release(&s->lock);
    // wake one waiter (if any) AFTER releasing the lock
    wakeup((void *)s);
    return 0;
}
