#include "library.h"
#include "user_input.h"

#include <stdio.h>
#include <unistd.h>

/* impl_1.c */
extern int gcd_euclid(int a, int b);
extern float pi_leibniz(int k);

static gcd_func *gcd = NULL;
static pi_func *pi = NULL;

int main(int argc, char *argv[]) {
    gcd = gcd_euclid;
    pi = pi_leibniz;

    char line[BUFSIZ];
    while (read_line(line, sizeof(line)) > 0) {
        char cmd = line[0];

        switch (cmd) {
            case '1': {
                int a, b;
                int n = sscanf(line, "1 %d %d", &a, &b);
                if (n != 2) {
                    const char msg[] = "command '1' usage: 1 arg1 arg2\n";
                    write(STDERR_FILENO, msg, sizeof(msg));
                    break;
                }

                int gcd_value = gcd(a, b);

                char buf[32];
                int len = sprintf(buf, "%d\n", gcd_value);

                write(STDOUT_FILENO, buf, len);
                break;
            }
            case '2': {
                int k;
                int n = sscanf(line, "2 %d", &k);
                if (n != 1) {
                    const char msg[] = "command '2' usage: 2 arg1\n";
                    write(STDERR_FILENO, msg, sizeof(msg));
                    break;
                }

                float pi_value = pi(k);

                char buf[32];
                int len = sprintf(buf, "%.6f\n", pi_value);

                write(STDOUT_FILENO, buf, len);
                break;
            }
            default: {
                const char msg[] = "error: invalid command\n";
                write(STDERR_FILENO, msg, sizeof(msg));
                break;
            }
        }
    }
    
    return 0;
}