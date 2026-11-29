#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 100000  // number of elements to add

// ---------- Stage 1: linear strategy via realloc ----------
void linear_realloc(void) {
    printf("\n=== Stage 1: Linear strategy (realloc, +100) ===\n");

    size_t capacity = 100;
    int* ptr = malloc(capacity * sizeof(int));
    if (!ptr) { perror("malloc"); exit(1); }

    size_t realloc_calls = 0, moves = 0;
    clock_t start = clock();

    for (size_t i = 0; i < N; i++) {
        if (i == capacity) {
            size_t new_cap = capacity + 100;
            int* old = ptr;
            int* tmp = realloc(ptr, new_cap * sizeof(int));
            if (!tmp) {
                fprintf(stderr, "realloc failed\n");
                free(ptr);
                exit(1);
            }
            realloc_calls++;
            if (tmp != old) moves++;
            ptr = tmp;
            capacity = new_cap;
        }
        ptr[i] = (int)i;
    }

    double elapsed_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    printf("Time: %.3f ms\n", elapsed_ms);
    printf("realloc calls: %zu\n", realloc_calls);
    printf("Address changes: %zu\n", moves);
    free(ptr);
}

// ---------- Stage 2: exponential strategy via realloc ----------
void exp_realloc(void) {
    printf("\n=== Stage 2: Exponential strategy (realloc, *2) ===\n");

    size_t capacity = 100;
    int* ptr = malloc(capacity * sizeof(int));
    if (!ptr) { perror("malloc"); exit(1); }

    size_t realloc_calls = 0, moves = 0;
    clock_t start = clock();

    for (size_t i = 0; i < N; i++) {
        if (i == capacity) {
            size_t new_cap = capacity * 2;
            int* old = ptr;
            int* tmp = realloc(ptr, new_cap * sizeof(int));
            if (!tmp) {
                fprintf(stderr, "realloc failed\n");
                free(ptr);
                exit(1);
            }
            realloc_calls++;
            if (tmp != old) moves++;
            ptr = tmp;
            capacity = new_cap;
        }
        ptr[i] = (int)i;
    }

    double elapsed_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    printf("Time: %.3f ms\n", elapsed_ms);
    printf("realloc calls: %zu\n", realloc_calls);
    printf("Address changes: %zu\n", moves);
    free(ptr);
}

// ---------- Stage 3.1: exponential strategy with manual relocation ----------
void exp_manual(void) {
    printf("\n=== Stage 3.1: Exponential strategy (malloc+memcpy+free) ===\n");

    size_t capacity = 100;
    int* ptr = malloc(capacity * sizeof(int));
    if (!ptr) { perror("malloc"); exit(1); }

    size_t moves = 0;
    clock_t start = clock();

    for (size_t i = 0; i < N; i++) {
        if (i == capacity) {
            size_t new_cap = capacity * 2;
            int* new_ptr = malloc(new_cap * sizeof(int));
            if (!new_ptr) { fprintf(stderr, "malloc failed\n"); free(ptr); exit(1); }

            memcpy(new_ptr, ptr, capacity * sizeof(int));

            printf("Relocation: address %p -> %p, copied %zu bytes\n",
                   (void*)ptr, (void*)new_ptr, capacity * sizeof(int));

            free(ptr);
            ptr = new_ptr;
            capacity = new_cap;
            moves++;
        }
        ptr[i] = (int)i;
    }

    double elapsed_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    printf("Time: %.3f ms\n", elapsed_ms);
    printf("Relocations: %zu\n", moves);
    free(ptr);
}

// ---------- Stage 3.2: linear strategy with manual relocation ----------
void linear_manual(void) {
    printf("\n=== Stage 3.2: Linear strategy (malloc+memcpy+free, +100) ===\n");
    printf("(no output inside the loop)\n");

    size_t capacity = 100;
    int* ptr = malloc(capacity * sizeof(int));
    if (!ptr) { perror("malloc"); exit(1); }

    size_t moves = 0;
    clock_t start = clock();

    for (size_t i = 0; i < N; i++) {
        if (i == capacity) {
            size_t new_cap = capacity + 100;
            int* new_ptr = malloc(new_cap * sizeof(int));
            if (!new_ptr) { fprintf(stderr, "malloc failed\n"); free(ptr); exit(1); }

            memcpy(new_ptr, ptr, capacity * sizeof(int));

            free(ptr);
            ptr = new_ptr;
            capacity = new_cap;
            moves++;
        }
        ptr[i] = (int)i;
    }

    double elapsed_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    printf("Time: %.3f ms\n", elapsed_ms);
    printf("Relocations: %zu\n", moves);
    free(ptr);
}

int main(void) {
    linear_realloc();
    exp_realloc();
    exp_manual();
    linear_manual();
    return 0;
}