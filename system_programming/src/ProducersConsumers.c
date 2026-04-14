/******************************************************************************
File: ProducersConsumers.c
Name: Adir Ozeri
Date: 24-12-2025
Reviewer: Nadav
******************************************************************************/

#include <stdio.h> /* printf */
#include <stdlib.h> /* malloc */
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#include "ProducersConsumers.h"
#include "SLL.h"
#include "CircularBuffer.h"
#include "CircularBufferThreadSafe.h"
 
#define SUCCESS 0
#define FAILURE 1

#define TRUE 1
#define FALSE 0

#define TOTAL_INFO 300
#define TOTAL_THREADS 3


#define CHECK_PTHREAD(func_call) \
    do { \
        int ret = (func_call); \
        if (0 != ret) \
        { \
            fprintf(stderr, "Error in %s: %d\n", #func_call, ret); \
            exit(EXIT_FAILURE); \
        } \
    } while (0)

volatile int ex1_full_g = FALSE;
volatile int ex2_full_list_g = FALSE;
volatile char buffer_g[1];

pthread_mutex_t mutex;
int info_table_g[TOTAL_INFO];
size_t info_location_g;
int list_size_g;
int conter_g;
int total_remove_g;
list_t* list;
cbuffer_t* cbuf;
int read_count_g = 0;
sem_t sem;
sem_t sem_can_i_write;
sem_t sem_can_i_read;
pthread_cond_t cond_prod;

th_cbuffer_t* ts_buff;

static void* Ex1Producer();
static void* Ex1Consumer();
static void* Ex2Producer();
static void* Ex2Consumer();
static void* Ex3Producer();
static void* Ex3Consumer();
static void* Ex4Producer();
static void* Ex4Consumer();
static void* Ex5Producer();
static void* Ex5Consumer();
static void* Ex6Producer();
static void* Ex6Consumer();

static void InitializeInformation();

static void InitializeInformation()
{
    size_t i = 0;
    for (i = 0; i < TOTAL_INFO; ++i)
    {
        info_table_g[i] = i;
    }
}
size_t total_reads = 0;

void Exercise6(void)
{
    pthread_t consumer[TOTAL_THREADS];
    pthread_t producer;
    size_t i = 0;
    
    CHECK_PTHREAD(pthread_cond_init(&cond_prod, NULL));
    CHECK_PTHREAD(pthread_mutex_init(&mutex, NULL));
    CHECK_PTHREAD(sem_init(&sem, 0, 0));
    
    CHECK_PTHREAD(pthread_create(&producer, NULL, Ex6Producer, NULL));
    
    for (i = 0; i < TOTAL_THREADS; ++i)
    {
        CHECK_PTHREAD(pthread_create(&consumer[i], NULL, Ex6Consumer, NULL));
    }
    
    CHECK_PTHREAD(pthread_join(producer, NULL));
    
    for (i = 0; i < TOTAL_THREADS; ++i)
    {
        CHECK_PTHREAD(pthread_join(consumer[i], NULL));
    }
    
    CHECK_PTHREAD(pthread_cond_destroy(&cond_prod));
    CHECK_PTHREAD(pthread_mutex_destroy(&mutex));
    CHECK_PTHREAD(sem_destroy(&sem));
}

size_t version = 0;
static void* Ex6Producer(void)
{
    size_t i = 0;
    char buffer[64] = {'\0'};
    int len = 0;
    
    
    while (1)
    {
        for (i = 0; i < TOTAL_THREADS; ++i)
        {
            CHECK_PTHREAD(sem_wait(&sem));
        }
        
        conter_g++;

        CHECK_PTHREAD(pthread_mutex_lock(&mutex));
        
        CHECK_PTHREAD(pthread_cond_broadcast(&cond_prod));
        ++version;

        CHECK_PTHREAD(pthread_mutex_unlock(&mutex));
        
        len = sprintf(buffer, "Producer: all prods read. new message %d\n", conter_g + 1);
        write(STDOUT_FILENO, buffer, len);
    }
    
    return NULL;
}

static void* Ex6Consumer(void* arg)
{
    char buffer[64] = {'\0'};
    int len = 0;
    int data = 0;
    size_t curr_version = 0;
    (void)arg;

    
    while (1)
    {
        curr_version = version;
        CHECK_PTHREAD(sem_post(&sem));
        CHECK_PTHREAD(pthread_mutex_lock(&mutex));
        
        while (version == curr_version)
        {
            pthread_cond_wait(&cond_prod, &mutex);
        }
        CHECK_PTHREAD(pthread_mutex_unlock(&mutex));
        data = conter_g;

        len = sprintf(buffer, "Consumer read: %d thread id = %ld\n", data, pthread_self());
        write(STDOUT_FILENO, buffer, len);
    }
    return NULL;
}

void Exercise5(void)
{
    pthread_t consumer[TOTAL_THREADS];
    pthread_t producer[TOTAL_THREADS];
    size_t i = 0;
    size_t element_count = 10;

    ts_buff = TS_CBufferCreate(element_count * sizeof(int));
    if (ts_buff == NULL)
    {
        return;
    }
	pthread_mutex_init(&mutex, NULL);
    
    conter_g = 0; 

    for (i = 0; i < TOTAL_THREADS; ++i)
    {
        pthread_create(&consumer[i], NULL, Ex5Consumer, NULL);
        pthread_create(&producer[i], NULL, Ex5Producer, NULL);
    }
    
    for (i = 0; i < TOTAL_THREADS; ++i)
    {
        pthread_join(consumer[i], NULL);
        pthread_join(producer[i], NULL);
    } 

    TS_CBufferDestroy(ts_buff);
	pthread_mutex_destroy(&mutex);

}

static void* Ex5Producer()
{
    long len = 0;
    char buffer[64] = {'\0'};
    int value = 0;

    while (1)
    {
        pthread_mutex_lock(&mutex);
        value = conter_g;
        ++conter_g;
        pthread_mutex_unlock(&mutex);

        TS_CBufferWrite(ts_buff, &value, sizeof(int));
        len = sprintf(buffer, "Prods read: %d thread id = %ld\n", value, pthread_self());
        write(STDOUT_FILENO, buffer, len);        
    }
    return NULL;
}

static void* Ex5Consumer()
{
    long len = 0;
    char buffer[64] = {'\0'};

    int data = 0; 
    while (1)
    {
        if (TS_CBufferRead(ts_buff, &data, sizeof(int)) == sizeof(int))
        {
            len = sprintf(buffer, "Cons read: %d thread id = %ld\n", data, pthread_self());
            write(STDOUT_FILENO, buffer, len);    
        }
    }
    return NULL;
}

void Exercise4(void)
{
    pthread_t consumer[10];
    pthread_t producer[10];
    size_t i = 0;
    size_t total_threads = 100;
    size_t element_count = 10;
    cbuf = CBufferCreate(sizeof(int) * element_count);
    conter_g = 0;

    CHECK_PTHREAD(sem_init(&sem_can_i_write, 0, element_count)); /* empty locations */
    CHECK_PTHREAD(sem_init(&sem_can_i_read, 0, 0)); /* full locations */
    CHECK_PTHREAD(pthread_mutex_init(&mutex, NULL));

    for (i = 0; i < total_threads; ++i)
    {
        CHECK_PTHREAD(pthread_create(&consumer[i], NULL, Ex4Consumer, NULL));
        CHECK_PTHREAD(pthread_create(&producer[i], NULL, Ex4Producer, NULL));
    }
    
    for (i = 0; i < total_threads; ++i)
    {
        CHECK_PTHREAD(pthread_join(consumer[i], NULL));
        CHECK_PTHREAD(pthread_join(producer[i], NULL));
    } 

    CBufferDestroy(cbuf);
    CHECK_PTHREAD(sem_destroy(&sem_can_i_write));
    CHECK_PTHREAD(sem_destroy(&sem_can_i_read));
    CHECK_PTHREAD(pthread_mutex_destroy(&mutex));
}

static void* Ex4Producer()
{
    char buffer[64] = {'\0'};
    int len = 0;
    int data = 0;
    
    while (1)
    {
       CHECK_PTHREAD(sem_wait(&sem_can_i_write));
       CHECK_PTHREAD(pthread_mutex_lock(&mutex));

       CBufferWrite(cbuf, &conter_g, sizeof(int));
       data = conter_g;
       ++conter_g;

       CHECK_PTHREAD(pthread_mutex_unlock(&mutex));
       CHECK_PTHREAD(sem_post(&sem_can_i_read));

       len = sprintf(buffer, "----Prod %d\n", data);
       write(STDOUT_FILENO, buffer, len);
    }

    return NULL;

}

static void* Ex4Consumer()
{
    char buffer[64] = {'\0'};
    int len = 0;
    int data = 0;
    
    
    while (1)
    {
        CHECK_PTHREAD(sem_wait(&sem_can_i_read));
        CHECK_PTHREAD(pthread_mutex_lock(&mutex));

        CBufferRead(cbuf, &data, sizeof(int));
        
        CHECK_PTHREAD(pthread_mutex_unlock(&mutex));
        CHECK_PTHREAD(sem_post(&sem_can_i_write));

        len = sprintf(buffer, "Cons %d\n", data);
        write(STDOUT_FILENO, buffer, len);
    }
    return NULL;
}

void Exercise3(void)
{
    pthread_t consumer[10];
    pthread_t producer[10];
    size_t i = 0;
    size_t total_threads = 10;
    list = SLLCreate();
    conter_g = 0;

    CHECK_PTHREAD(sem_init(&sem, 0, 0));
    CHECK_PTHREAD(pthread_mutex_init(&mutex, NULL));

    for (i = 0; i < total_threads; ++i)
    {
        CHECK_PTHREAD(pthread_create(&consumer[i], NULL, Ex3Consumer, NULL));
        CHECK_PTHREAD(pthread_create(&producer[i], NULL, Ex3Producer, NULL));
    }
    
    for (i = 0; i < total_threads; ++i)
    {
        CHECK_PTHREAD(pthread_join(consumer[i], NULL));
        CHECK_PTHREAD(pthread_join(producer[i], NULL));
    } 

    CHECK_PTHREAD(sem_destroy(&sem));
    CHECK_PTHREAD(pthread_mutex_destroy(&mutex));
}

static void* Ex3Producer()
{
    char buffer[64] = {'\0'};
    int len = 0;
    int* data = 0;
    
    while (1)
    {
       data = malloc(sizeof(int)); 
       *data = conter_g;
       
       CHECK_PTHREAD(pthread_mutex_lock(&mutex));
       ++conter_g;
       SLLInsert(list, data, SLLEnd(list));   
       CHECK_PTHREAD(pthread_mutex_unlock(&mutex));

       CHECK_PTHREAD(sem_post(&sem));

       len = sprintf(buffer, "----Prod %d\n", *(int*)data);
       write(STDOUT_FILENO, buffer, len);
    }

    return NULL;
}

static void* Ex3Consumer()
{
    char buffer[64] = {'\0'};
    int len = 0;
    void* data = NULL;
    
    while (1)
    {
        CHECK_PTHREAD(sem_wait(&sem));
        CHECK_PTHREAD(pthread_mutex_lock(&mutex));
        data = SLLGetData(SLLBegin(list));
        SLLRemoveAt(list, SLLBegin(list));
        CHECK_PTHREAD(pthread_mutex_unlock(&mutex));

        len = sprintf(buffer, "Cons %d\n", *(int*)data);
        write(STDOUT_FILENO, buffer, len);
        
        free(data);
        data = NULL;
    }
    return NULL;
}

void Exercise2(void)
{
    pthread_t consumer[10];
    pthread_t producer[10];
    size_t i = 0;
    total_remove_g = 0;
    info_location_g = 0;
    list_size_g = 0;

    list = SLLCreate();
    if (NULL == list)
	{
		return;
	}

    InitializeInformation();

    CHECK_PTHREAD(pthread_mutex_init(&mutex, NULL));

    for (i = 0; i < 10; ++i)
    {
        CHECK_PTHREAD(pthread_create(&consumer[i], NULL, Ex2Consumer, NULL));
        CHECK_PTHREAD(pthread_create(&producer[i], NULL, Ex2Producer, NULL));
    }

    for (i = 0; i < 10; ++i)
    {
        CHECK_PTHREAD(pthread_join(consumer[i], NULL));
        CHECK_PTHREAD(pthread_join(producer[i], NULL));
    } 
    CHECK_PTHREAD(pthread_mutex_destroy(&mutex));
}

static void* Ex2Producer()
{
    char buffer[64] = {'\0'};
    int len = 0;

    while (1)
    {
        CHECK_PTHREAD(pthread_mutex_lock(&mutex));

        if (info_location_g >= TOTAL_INFO)
        {
            CHECK_PTHREAD(pthread_mutex_unlock(&mutex));
            break;
        }

        SLLInsert(list, &info_table_g[info_location_g], SLLEnd(list));
        
        ++info_location_g;
        ++list_size_g;
        CHECK_PTHREAD(pthread_mutex_unlock(&mutex));

        len = sprintf(buffer, "Prod %d\n", info_table_g[info_location_g]);
        write(STDOUT_FILENO, buffer, len);
    }

    return NULL;
}

static void* Ex2Consumer()
{
    char buffer[64] = {'\0'};
    int len = 0;
    void* data = NULL;
    int has_data = 0;
    sll_iterator_t iter;
    
    while (1)
    {
        has_data = 0;
        
        CHECK_PTHREAD(pthread_mutex_lock(&mutex));
        if (total_remove_g >= TOTAL_INFO)
        {
            pthread_mutex_unlock(&mutex);
            break;
        }
        if(0 < list_size_g)
        {
            iter = SLLBegin(list);

            data = SLLGetData(iter);
            SLLRemoveAt(list, iter);
            --list_size_g;
            ++total_remove_g;
            has_data = 1;

        }
        CHECK_PTHREAD(pthread_mutex_unlock(&mutex));
        if (has_data)
        {
            len = sprintf(buffer, "*Cons %d\n", *(int*)data);
            write(STDOUT_FILENO, buffer, len);
        }

    }
    return NULL;
}

void Exercise1(void)
{
    pthread_t consumer;
    pthread_t producer;

    CHECK_PTHREAD(pthread_create(&consumer, NULL, Ex1Consumer, NULL));
    CHECK_PTHREAD(pthread_create(&producer, NULL, Ex1Producer, NULL));

    CHECK_PTHREAD(pthread_join(consumer, NULL));
    CHECK_PTHREAD(pthread_join(producer, NULL));

}

static void* Ex1Consumer()
{
    size_t size = 35;
    size_t i = 0;
    
    char buffer[36] = {'\0'};

    while(i < size)
    {
        while (ex1_full_g == FALSE);
        buffer[i] = buffer_g[0];
        __sync_add_and_fetch(&i, 1);
        ex1_full_g = FALSE;
    }

    printf("buffer copied: %s\n", buffer);
    return NULL;

}

static void* Ex1Producer()
{
    size_t size = 35;
    size_t i = 0;
    
    char buffer[] = "123456789abcdefghijklmnopqrstuvwxyz";

    while(i < size)
    {
        while (ex1_full_g == TRUE);
        buffer_g[0] = buffer[i];
        ++i;
        ex1_full_g = TRUE;
    }
    return NULL;
}