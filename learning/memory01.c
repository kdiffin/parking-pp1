#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int initialized = 11;
static int zero_initialized;

int main(void)
{
    int local = 18;

    int *dynamic = malloc(sizeof *dynamic);

    if (dynamic == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    *dynamic = 99;

    printf("PID: %ld\n", (long)getpid());

    printf("&local:              %p\n", (void *)&local);
    printf("&dynamic:            %p\n", (void *)&dynamic);
    printf("dynamic (points to):  %p\n", (void *)dynamic);

    printf("&initialized:        %p\n", (void *)&initialized);
    printf("&zero_initialized:   %p\n", (void *)&zero_initialized);

    puts("\nPress Enter to release the allocation and exit...");
    (void)getchar();

    free(dynamic);

    return EXIT_SUCCESS;
}
