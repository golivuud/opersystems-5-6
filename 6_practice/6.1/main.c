#define _GNU_SOURCE
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

static char shared[32];
static sem_t sem;

static void *writer(void *arg)
{
    (void)arg;
    unsigned long record = 0;

    for (;;) {
        if (sem_wait(&sem) == -1)
            return NULL;
        snprintf(shared, sizeof shared, "%lu", ++record);
        sem_post(&sem);
        sleep(1);
    }
}

static void *reader(void *arg)
{
    (void)arg;
    for (;;) {
        if (sem_wait(&sem) == -1)
            return NULL;
        if (shared[0] != '\0')
            printf("TID %d: %s\n", gettid(), shared);
        sem_post(&sem);
        sleep(1);
    }
}

int main(void)
{
    pthread_t thread;

    if (sem_init(&sem, 0, 1) == -1) {
        perror("sem_init");
        return 1;
    }
    if (pthread_create(&thread, NULL, writer, NULL) != 0 ||
        pthread_create(&thread, NULL, reader, NULL) != 0) {
        fputs("Ошибка создания потока\n", stderr);
        return 1;
    }
    pthread_exit(NULL);
}
