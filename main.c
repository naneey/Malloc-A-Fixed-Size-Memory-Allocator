#include "mymalloc.h"
#include <stdio.h>

int main(){

    printf("\nTest 1: Simple allocation and freeing\n");
    void *ptr1 = my_malloc(100);
    my_free(ptr1);
    printf("\n");

    printf("\nTest2: Multiple allocation\n");
    void *ptr2 = my_malloc(50);
    void *ptr3 = my_malloc(200);
    void *ptr4 = my_malloc(4);    
    printf("\n");


    printf("\nTest3: Multiple free at different order\n");
    my_free(ptr2);
    my_free(ptr4);
    my_free(ptr3);
    printf("\n");

    printf("\nTest4: Allocating large block that exceeds 5KB\n");
    my_malloc(6000);
    printf("\n");

    printf("\nTest5: Zero Bytes allocation\n");
    void* block_Zero = my_malloc(0);
    if (block_Zero != NULL){
        printf("Something is wrong. Allocated memory for 0 bytes\n");
    }
    printf("\n");

    printf("\nTest6: Null pointer free\n");
    my_free(NULL);
    printf("\n");

    return 0;

}