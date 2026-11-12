#include <fcntl.h>
#include <stdint.h>
#include <stdbool.h>

#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdio.h>

#include <unistd.h>
#include <sys/fcntl.h>
#include <wait.h>
#include <semaphore.h>
#include <sys/mman.h>

const char CHILD_NAME[]  = "./child";
const char SHM_NAME[] = "my_shm";
const char SEM_READY1[] = "sem_r1";
const char SEM_DONE1[]  = "sem_d1";
const char SEM_READY2[] = "sem_r2";
const char SEM_DONE2[]  = "sem_d2";

typedef struct {
    char data[BUFSIZ];
    size_t length;
    int is_eof;
} Message;

typedef struct {
    Message msg1;
    Message msg2;
} SharedData;

static int rand_percent(void)
{
    int limit = RAND_MAX - (RAND_MAX % 100);
    int r;
    do { r = rand(); } while (r >= limit);
    return r % 100;
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        const char msg[] = "usage: ./child filename1 filename2\n";
        write(STDERR_FILENO, msg, sizeof(msg) - 1);
        exit(EXIT_FAILURE);
    }

	int shm = shm_open(SHM_NAME, O_RDWR | O_CREAT | O_TRUNC, 0777);
	if (shm == -1) {
		const char msg[] = "error: failed to create SHM\n";
		write(STDERR_FILENO, msg, sizeof(msg));
		_exit(EXIT_FAILURE);
	}

	if (ftruncate(shm, sizeof(SharedData)) == -1) {
		const char msg[] = "error: failed to resize SHM\n";
		write(STDERR_FILENO, msg, sizeof(msg));
		_exit(EXIT_FAILURE);
	}

	SharedData *shm_buf = mmap(NULL, sizeof(SharedData), PROT_WRITE, MAP_SHARED, shm, 0);
	if (shm_buf == MAP_FAILED) {
		const char msg[] = "error: failed to map SHM\n";
		write(STDERR_FILENO, msg, sizeof(msg));
		_exit(EXIT_FAILURE);
	}

	
    sem_t *sem_r1 = sem_open(SEM_READY1, O_CREAT, 0777, 0);
    sem_t *sem_d1 = sem_open(SEM_DONE1,  O_CREAT, 0777, 1);
    sem_t *sem_r2 = sem_open(SEM_READY2, O_CREAT, 0777, 0);
    sem_t *sem_d2 = sem_open(SEM_DONE2,  O_CREAT, 0777, 1);
	if (sem_r1 == SEM_FAILED || sem_d1 == SEM_FAILED ||
		sem_r2 == SEM_FAILED || sem_d2 == SEM_FAILED) {
		const char msg[] = "error: failed to create semaphore\n";
		write(STDERR_FILENO, msg, sizeof(msg));
		_exit(EXIT_FAILURE);
	}

    pid_t child1 = fork();
    if (child1 == 0) {
		char *args[] = { (char *)CHILD_NAME, "1", argv[1], NULL };
		execv(CHILD_NAME, args);

        const char msg[] = "error: failed to exec\n";
		write(STDERR_FILENO, msg, sizeof(msg));
		_exit(EXIT_FAILURE);
    } else if (child1 == -1) {
		const char msg[] = "error: failed to fork\n";
		write(STDERR_FILENO, msg, sizeof(msg));
		_exit(EXIT_FAILURE);
	}

	pid_t child2 = fork();
    if (child2 == 0) {
		char *args[] = { (char *)CHILD_NAME, "2", argv[2], NULL };
		execv(CHILD_NAME, args);

        const char msg[] = "error: failed to exec\n";
		write(STDERR_FILENO, msg, sizeof(msg));
		_exit(EXIT_FAILURE);
    } else if (child2 == -1) {
		const char msg[] = "error: failed to fork\n";
		write(STDERR_FILENO, msg, sizeof(msg));
		_exit(EXIT_FAILURE);
	}

	char buf[BUFSIZ];
    while (fgets(buf, sizeof(buf), stdin)) {
        size_t len = strlen(buf);
        if (rand_percent() < 80) {
            sem_wait(sem_d1);
            strcpy(shm_buf->msg1.data, buf);
            shm_buf->msg1.length = len;
            shm_buf->msg1.is_eof = 0;
            sem_post(sem_r1);
        } else {
            sem_wait(sem_d2);
            strcpy(shm_buf->msg2.data, buf);
            shm_buf->msg2.length = len;
            shm_buf->msg2.is_eof = 0;
            sem_post(sem_r2);
        }
    }

	sem_wait(sem_d1);
    shm_buf->msg1.is_eof = 1;
    sem_post(sem_r1);

    sem_wait(sem_d2);
    shm_buf->msg2.is_eof = 1;
    sem_post(sem_r2);

    wait(NULL);
    wait(NULL);

    sem_unlink(SEM_READY1); sem_unlink(SEM_DONE1);
	sem_unlink(SEM_READY2); sem_unlink(SEM_DONE2);
	sem_close(sem_r1); sem_close(sem_d1);
	sem_close(sem_r2); sem_close(sem_d2);

	munmap(shm_buf, sizeof(SharedData));
	close(shm);
	shm_unlink(SHM_NAME);
}