#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int global_shared_count = 0;

__thread int local_thread_id = 0;

void level_3(int val);
void level_2(int val);
void level_1(int val);
void* thread_entry(void* arg);

void level_3(int val) {
    int stack_secret = val * 111;
    printf("Thread %d: Stack Secret at Level 3 is %d\n", local_thread_id, stack_secret);
    
    while(1) {
        sleep(1);
    }
}

void level_2(int val) {
    int next_val;
    next_val = val + 1;
    level_3(next_val);
}

void level_1(int val) {
    int next_val;
    next_val = val + 1;
    level_2(next_val);
}

void* thread_entry(void* arg) {
    int* heap_val = (int*)malloc(sizeof(int));
    
    local_thread_id = *((int*)arg);
    *heap_val = local_thread_id * 10;
    
    printf("Thread %d: Heap value is %d\n", local_thread_id, *heap_val);
    
    level_1(*heap_val);
    
    free(heap_val); 
    return NULL;
}

int main() {
    pthread_t t1, t2;
    int id1;
    int id2;

    id1 = 1;
    id2 = 2;

    pthread_create(&t1, NULL, thread_entry, &id1);
    pthread_create(&t2, NULL, thread_entry, &id2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}