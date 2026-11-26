#include "library.h"
#include "user_input.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dlfcn.h>

const char LIB_1_PATH[] = "./lib_impl_1.so";
const char LIB_2_PATH[] = "./lib_impl_2.so";

static gcd_func *gcd = NULL;
static pi_func *pi = NULL;

int main(int argc, char *argv[]) {
    int cur_lib_num = 1;
    void *library = dlopen(LIB_1_PATH, RTLD_GLOBAL | RTLD_LAZY);
	if (library == NULL) {
		const char msg[] = "error: failed to open standard math library\n";
		write(STDERR_FILENO, msg, sizeof(msg));
		return EXIT_FAILURE;
	}

	gcd = dlsym(library, "gcd_euclid");
	pi =  dlsym(library, "pi_leibniz");

    char line[BUFSIZ];
    while (read_line(line, sizeof(line)) > 0) {
        char cmd = line[0];

        switch (cmd) {
            case '0': {
                int new_lib_num = (cur_lib_num == 1) ? 2 : 1;
                const char *new_lib_path = (new_lib_num == 1) ? LIB_1_PATH : LIB_2_PATH;
                void *tmp_library = dlopen(new_lib_path, RTLD_GLOBAL | RTLD_LAZY);
                if (tmp_library == NULL) {
                    const char msg[] = "error: failed to change math library\n";
                    write(STDERR_FILENO, msg, sizeof(msg));
                    break;
                }

                if (new_lib_num == 1) {
                    gcd = dlsym(tmp_library, "gcd_euclid");
                    pi =  dlsym(tmp_library, "pi_leibniz");
                } else {
                    gcd = dlsym(tmp_library, "gcd_naive");
                    pi =  dlsym(tmp_library, "pi_wallis");
                }

                dlclose(library);
                library = tmp_library;
                cur_lib_num = new_lib_num;
                const char msg[] = "succesfully changed math library\n";
                write(STDERR_FILENO, msg, sizeof(msg));
                break;
            }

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

    dlclose(library);
    
    return 0;
}