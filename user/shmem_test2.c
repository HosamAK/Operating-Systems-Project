#include "user.h"

#define PGROUNDDOWN(a) (((a)) & ~(4096-1))


int main() {
    printf("Parent before: %d\n", memsize());
    char* memory = malloc(10000); 
    printf("Parent after: %d\n", memsize());
    int par_pid = getpid();
    
    if(fork() != 0) {
        wait(0);
        printf("Parent: %s\n", memory);
    } else {
        printf("Child before: %d\n", memsize());
        char* ptr;
        int child_pid = getpid();
        if((ptr = (char*) map_shared_pages(par_pid, child_pid, (uint64)memory, 20)) < 0){
            printf("Shared mapping error\n");
            exit(0);
        }
        strcpy(ptr, "Hello daddy");

        printf("Child after: %d\n", memsize());

        int pid = getpid();
        unmap_shared_pages(pid, (uint64)ptr, 20);
        printf("Child unmapping: %d\n", memsize());
        malloc(81920);
        printf("Child malloc: %d\n", memsize()); 
    }

    return 0;
}