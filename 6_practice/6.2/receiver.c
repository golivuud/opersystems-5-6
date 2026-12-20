#include <stdio.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <time.h>
#include <unistd.h>

int main(void)
{
    int id = shmget(56092, 128, 0600);
    int sem = semget(56092, 2, 0600);
    char *text = shmat(id, NULL, 0);
    if (id == -1 || sem == -1 || text == (void *)-1) {
        perror("IPC");
        return 1;
    }

    struct sembuf read_msg = {1, -1, 0};
    struct sembuf release = {0, 1, 0};
    for (;;) {
        if (semop(sem, &read_msg, 1) == -1)
            break;
        time_t now = time(NULL);
        printf("Получатель PID %d, %.24s | Отправитель %s\n",
               getpid(), ctime(&now), text);
        if (semop(sem, &release, 1) == -1)
            break;
    }
    perror("semop");
    return 1;
}
