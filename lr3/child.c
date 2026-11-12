#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <semaphore.h>
#include <string.h>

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

int main(int argc, char *argv[]) {
    if (argc != 3) return 1;
    
    int id = atoi(argv[1]);
    char *filename = argv[2];

    int shm = shm_open(SHM_NAME, O_RDWR, 0);
	if (shm == -1) {
		const char msg[] = "error: failed to create shm_buf\n";
		write(STDERR_FILENO, msg, sizeof(msg));
		_exit(EXIT_FAILURE);
	}

    SharedData *shm_buf = mmap(NULL, sizeof(SharedData), PROT_READ | PROT_WRITE, MAP_SHARED, shm, 0);
	if (shm_buf == MAP_FAILED) {
		const char msg[] = "error: failed to map shm_buf\n";
		write(STDERR_FILENO, msg, sizeof(msg));
		_exit(EXIT_FAILURE);
	}

    sem_t *sem_ready = sem_open(id == 1 ? SEM_READY1 : SEM_READY2, 0);
    sem_t *sem_done  = sem_open(id == 1 ? SEM_DONE1  :  SEM_DONE2, 0);

    int file_fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0777);
    if (file_fd == -1) {
		const char msg[] = "error: failed to open file\n";
		write(STDERR_FILENO, msg, sizeof(msg));
		_exit(EXIT_FAILURE);
    }

    Message *my_msg = (id == 1) ? &shm_buf->msg1 : &shm_buf->msg2;

    while (1) {
        sem_wait(sem_ready);

        if (my_msg->is_eof) {
            sem_post(sem_done);
            break;
        }

        for (int i = 0, j = my_msg->length - 2; i < j; i++, j--) {
            char t = my_msg->data[i];
            my_msg->data[i] = my_msg->data[j];
            my_msg->data[j] = t;
        }
        
        write(file_fd, my_msg->data, my_msg->length);

        sem_post(sem_done);
    }

    close(file_fd);
    munmap(shm_buf, sizeof(SharedData));
    close(shm);
    sem_close(sem_ready);
    sem_close(sem_done);

    return 0;
}