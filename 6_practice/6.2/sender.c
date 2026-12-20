#include <stdio.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <time.h>
#include <unistd.h>

int main(void)
{
    int id = shmget(56092, 128, IPC_CREAT | 0600);
    int sem = semget(56092, 2, IPC_CREAT | 0600);
    char *text = shmat(id, NULL, 0);
    if (id == -1 || sem == -1 || text == (void *)-1) {
        perror("IPC");
        return 1;
    }

    // В начале буфер свободен, готовой строки нет.
    if (semctl(sem, 0, SETVAL, 1) == -1 ||
        semctl(sem, 1, SETVAL, 0) == -1) {
        perror("semctl");
        return 1;
    }

    struct sembuf take = {0, -1, 0};
    struct sembuf ready = {1, 1, 0};
    for (;;) {
        if (semop(sem, &take, 1) == -1)
            break;
        time_t now = time(NULL);
        snprintf(text, 128, "PID %d, %.24s", getpid(), ctime(&now));
        if (semop(sem, &ready, 1) == -1)
            break;
        sleep(3);
    }
    perror("semop");
    return 1;
}
