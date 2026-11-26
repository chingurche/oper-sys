#include <unistd.h>

#ifndef USER_INPUT_H
#define USER_INPUT_H

static inline ssize_t read_line(void *buf, size_t count) {
    char *ptr = (char *)buf;
    size_t len = 0;

    for (len = 0; len < count - 1; len++) {
        ssize_t n = read(STDIN_FILENO, &ptr[len], 1);
        
        if (n < 0) return n;
        if (n == 0) {
            if (len == 0) return 0;
            break;
        }

        if (ptr[len] == '\n') {
            len++;
            break;
        }
    }

    ptr[len] = '\0';
    return len; 
}

#endif