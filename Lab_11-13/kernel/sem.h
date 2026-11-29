// kernel/sem.h - kernel semaphores (Lab 13)
#ifndef XV6_SEM_H
#define XV6_SEM_H

#define NSEM 8

struct sem {
    int value;
    int used;
    struct spinlock lock;
};

extern struct sem sems[NSEM];

void sem_init_k(int id, int value);   // used by sys_sem_init
int  sem_down_k(int id);              // used by sys_sem_down
int  sem_up_k(int id);                // used by sys_sem_up
#endif
