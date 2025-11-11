#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 27

static void die(const char *s) { perror(s); exit(1); }

int main(void) {
    int shmid, retval;
    key_t key = 5678;
    char *shm, *s;

    if ((shmid = shmget(key, MAXSIZE, 0666)) < 0) die("shmget");
    if ((shm = shmat(shmid, NULL, 0)) == (char *)-1) die("shmat");

    for (s = shm; *s != '\0'; s++) putchar(*s);
    putchar('\n');

    *shm = '*'; // signal

    if ((retval = shmdt(shm)) < 0) perror("shmdt");
    // If server is the one removing the segment, skip this:
    // if ((retval = shmctl(shmid, IPC_RMID, NULL)) < 0) perror("shmctl IPC_RMID");
    return 0;
}