#include <stdio.h>
#include "my_allocator.h"

int main(void) {
    printf("=== TESTING CUSTOM MEMORY ALLOCATOR ===\n");

    print_heap_status();

    printf("[1] Allocating 100 bytes for int array...\n");
    int *arr = (int *)my_malloc(100 * sizeof(int));
    for (int i = 0; i < 5; i++) arr[i] = (i + 1) * 10;
    print_heap_status();

    printf("[2] Allocating 50 bytes for string...\n");
    char *str = (char *)my_malloc(50);
    print_heap_status();

    printf("[3] Freeing int array...\n");
    my_free(arr);
    print_heap_status();

    printf("[4] Allocating 40 bytes (should reuse freed block)...\n");
    double *nums = (double *)my_malloc(5 * sizeof(double));
    print_heap_status();

    printf("[5] Freeing remaining allocations...\n");
    my_free(str);
    my_free(nums);
    print_heap_status();

    printf("=== TEST COMPLETED SUCCESSFULLY ===\n");
    return 0;
}
