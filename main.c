#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>

int g_initialized = 42;
int g_uninitialized;

void test_stack(int depth)
{
    char buffer[1024];           /* 1 KB on the stack per frame */
    printf("depth = %d, &buffer[0] = %p\n", depth, (void*)&buffer[0]);
    if (depth < 5) {
        test_stack(depth + 1);
    }
}
void stage4_leak(int do_free)
{
    int *arr = malloc(10 * sizeof(int));
    if (!arr) { perror("malloc"); exit(1); }

    for (int i = 0; i < 10; i++) arr[i] = i * i;

    printf("=== Stage 4: heap array ===\n");
    for (int i = 0; i < 10; i++) printf("%d ", arr[i]);
    printf("\n");

    if (do_free) {
        free(arr);
        printf("freed.\n");
    } else {
        printf("NOT freed (leak).\n");
    }
    printf("\n");
}

int main()
{
    int local = 7;
    int *heap  = malloc(100);
    if (!heap) { perror("malloc"); exit(1); }
// STAGE 1 ----------------------------------------------------------------------------------
    printf("=== Stage 1: Memory map ===\n");
    printf("PID:            %d\n", getpid());
    printf(".data  (g_init): %p\n", (void*)&g_initialized);
    printf(".bss   (g_unin): %p\n", (void*)&g_uninitialized);
    printf("stack  (local):  %p\n", (void*)&local);
    printf("heap   (malloc): %p\n", (void*)heap);
    printf("text   (main):   %p\n", (void*)main);
    printf("\n");
    printf("PID %d waiting — press Enter to exit...\n", getpid());
    //getchar();
// STAGE 2 ----------------------------------------------------------------------------------
    test_stack(0);
// STAGE 3 ----------------------------------------------------------------------------------
    uint32_t x = 0x41424344;
    unsigned char *ptr = (unsigned char *)&x;
    for (int i = 0; i < 4; i++) {
        printf("actually byte[%d] @ %p: 0x%02X  '%c'\n", i, (void*)(ptr + i), ptr[i], ptr[i]);
    }

// STAGE 4 ----------------------------------------------------------------------------------
    stage4_leak(0);
    return 0;
}











