#include "user.h"

int main() {
    void* memory = malloc(10000); 
    int par_pid = getpid();
    
    if(fork() != 0) {
        strcpy((char*)memory, "Hello child");
        wait(0);
    } else {
        char* ptr;
        int child_pid = getpid();
        int check = (ptr = (char*) map_shared_pages(par_pid, child_pid, (uint64)memory, 20)) < 0;
        if(check){
            printf("Shared mapping error\n");
            exit(0);
        }
        printf("Child: %s\n", ptr);
        exit(0);
    }

    return 0;
}