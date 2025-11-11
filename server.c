#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAXSIZE 27

static void die(const char *s) { perror(s); exit(1); }

int main(void) {
    int shmid;
    key_t key = 5678;
    char *shm, *s;

    if ((shmid = shmget(key, MAXSIZE, IPC_CREAT | 0666)) < 0) die("shmget");
    if ((shm = shmat(shmid, NULL, 0)) == (char *)-1) die("shmat");

    s = shm;
    for (char c = 'a'; c <= 'z' && (s - shm) < MAXSIZE - 1; c++) *s++ = c;
    *s = '\0'; // null-terminate

    while (*shm != '*') sleep(1);

    if (shmdt(shm) < 0) perror("shmdt");
    if (shmctl(shmid, IPC_RMID, NULL) < 0) perror("shmctl IPC_RMID"); // server cleans up
    return 0;
}