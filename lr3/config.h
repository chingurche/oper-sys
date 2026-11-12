#ifndef CONFIG_H
#define CONFIG_H

#include <stdio.h>
#include <stdlib.h>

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

#endif