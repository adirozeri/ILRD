#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/time.h>
#include <omp.h>


#define SIZE 60000
#define MAX(a,b) (a)<(b) ? (b) : (a)
#define MIN(a,b) (a)<(b) ? (a) : (b)
#define MINVAL 2000
#define MAXVAL 50

int g_arr[SIZE] = {0};

void* ArrAssign(void* num)
{
    g_arr[*(int*)num] =  *(int*)num;
    return NULL;
}

typedef struct thread_data_s
{
	int index;
	char padding[60];
} thread_data_t;


int ex1()
{
    pthread_t threads[SIZE];
    int i = 0;
    int indices[SIZE] = {0};

    printf("Running Ex1 num threads: %ld\n", (size_t)SIZE);
    for (i = 0; i < SIZE; ++i)
    {
        indices[i] = i;
        pthread_create(&threads[i], NULL, ArrAssign, &indices[i]);
    }
    printf("%d finished goinf to 10 sec sleep\n", i);
    sleep(10);

        
    printf("done sleep, checking restuls\n");
    i=0;
    while (i<SIZE &&(g_arr[i] == i))
    {
        ++i;
    }
    printf("i = %d\n", i);
    return 0;
}

int ex2()
{
    pthread_t threads[SIZE];
    int i = 0;
    int indices[SIZE] = {0};
    printf("Running Ex2 num threads: %ld\n", (size_t)SIZE);
    
    for (i = 0; i < SIZE; ++i)
    {
        indices[i] = i;
        while (0 != pthread_create(&threads[i], NULL, ArrAssign, &indices[i]))
        {
            printf("creation of %d failed\n",i);
        }
    }
    printf("finished goinf to 10 sec sleep\n");
    sleep(10);
    printf("done sleep, checking restuls\n");
    i=0;
    while (i<SIZE &&(g_arr[i] == i))
    {
        ++i;
    }
    printf("i = %d\n", i);
    return 0;
}

int ex3()
{
    pthread_t threads[SIZE];
    int i = 0;
    pthread_attr_t attr;
    int indices[SIZE] = {0};
    pthread_attr_init(&attr);
	pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    for (i = 0; i < SIZE; ++i)
    {
        indices[i] = i;
        while (0 != pthread_create(&threads[i], &attr, ArrAssign, &indices[i]))
        {
            printf("creation of %d failed\n",i);
        }    

    }
    pthread_attr_destroy(&attr);
    printf("finished goinf to 10 sec sleep\n");
    sleep(10);
    printf("done sleep, checking restuls\n");
    i=0;
    while (i<SIZE &&(g_arr[i] == i))
    {
        ++i;
    }
    printf("i = %d\n", i);
    return 0;
}






int ex34a(void)
{
	pthread_t thread;
	pthread_attr_t attr;
	thread_data_t* data = NULL;
	int i = 0;
	int result = 0;
	
	data = malloc(SIZE * sizeof(thread_data_t));
	if (NULL == data)
	{
		return 1;
	}
	
	pthread_attr_init(&attr);
	pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
	
	for (i = 0; i < SIZE; ++i)
	{
		data[i].index = i;
		
		while (0 != (result = pthread_create(&thread, &attr, ArrAssign, &data[i])))
		{
			/* pthread_create failed, retry */
		}
	}
	
	pthread_attr_destroy(&attr);
	
	sleep(10);
	
	for (i = 0; i < SIZE; ++i)
	{
		if (g_arr[i] != i)
		{
			printf("Error at index %d: expected %d, got %d\n", i, i, g_arr[i]);
			free(data);
			return 1;
		}
	}
	
	printf("All values correct!\n");
	free(data);
	
	return 0;
}

typedef struct ThreadData
{
    size_t start;
    size_t end;
    size_t number;
    size_t respond;

}ex4_thread_data_t;

void* TotalDivisors(void* data)
{
    size_t i = 0;
    long sum_divisors = 0;
    ex4_thread_data_t* curr_data = (ex4_thread_data_t*)data;

    for (i = curr_data->start; i <= curr_data->end; ++i)
    {
        if ((curr_data->number % i) == 0)
        {
            sum_divisors += i;
        }
    }
    curr_data->respond = sum_divisors;
    return NULL;
}


void ex4_5()
{
    pthread_t threads[SIZE];
    size_t number = 100000000;
    ex4_thread_data_t data[SIZE];
    size_t total_threads = 0;
    size_t block_size = 0;
    size_t sum_divisors = 0;
    size_t i = 0;
    struct timeval start;
    struct timeval end;
    double elapsed = 0.0;
    size_t minval_tries = 0;
    
    /* total_digits = CountDigits(number); */
    printf("\n%-10s %-12s %-15s %-12s\n", "Threads", "Block Size", "Sum", "Time (sec)");
    printf("--------------------------------------------------------\n");
    block_size = number;
    while(block_size > 100)
    {
        ++minval_tries;
        block_size = block_size / 2;
        total_threads = number / block_size;
        if (total_threads > SIZE)
        {
            break;
        }
        

        gettimeofday(&start, NULL);

        for (i = 0; i < total_threads; ++i)
        {
            
            data[i].start = (i*block_size)+1;
            data[i].end = (i+1)*block_size;
            data[i].number = number;
            data[i].respond = 0;
            if (i == total_threads - 1)
            {
                data[i].end = number;
            }

            if (0 != pthread_create(&threads[i], NULL, TotalDivisors, (void*)&data[i]))
            {
                printf("Failed to create thread\n");
                return;
            }
        }

        
        
        for (i = 0; i < total_threads; ++i)
        {
            pthread_join(threads[i], NULL);
            sum_divisors += data[i].respond;
            
        }
        
        gettimeofday(&end, NULL);
        elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;

        printf("%-10ld %-12ld %-15ld %-12.6f\n", total_threads, block_size, sum_divisors, elapsed);
        sum_divisors = 0;
    }
    printf("\nDone trying threads, starting single thread.\n");

    sum_divisors = 0;
    gettimeofday(&start, NULL);
    for (i = 1; i <= number; ++i)
    {
        if ((number % i) == 0)
        {
            sum_divisors += i;
        }
    }
    gettimeofday(&end, NULL);
    elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
    printf("%-10ld %-12ld %-15ld %-12.6f\n", (size_t)1, number, sum_divisors, elapsed);
    
}

void ex6()
{
    size_t number = 100000000;
    size_t total_threads = 0;
    size_t block_size = 0;
    size_t sum_divisors = 0;
    size_t i = 0;
    double start_time = 0.0;
    double end_time = 0.0;
    double elapsed = 0.0;
    
    printf("\n%-10s %-12s %-15s %-12s\n", "Threads", "Block Size", "Sum", "Time (sec)");
    printf("--------------------------------------------------------\n");
    
    block_size = number;
    while(block_size > 100)
    {
        block_size = block_size / 2;
        total_threads = number / block_size;
        if (total_threads > SIZE)
        {
            break;
        }
        
        sum_divisors = 0;
        
        omp_set_num_threads(total_threads);
        
        start_time = omp_get_wtime(); 
        
        #pragma omp parallel for reduction(+:sum_divisors)
        for (i = 1; i <= number; ++i)
        {
            if ((number % i) == 0)
            {
                sum_divisors += i;
            }
        }
        
        end_time = omp_get_wtime();
        elapsed = end_time - start_time;
        
        printf("%-10ld %-12ld %-15ld %-12.6f\n", total_threads, block_size, sum_divisors, elapsed);
    }
    
    printf("\nDone trying threads, starting single thread.\n");
    
    sum_divisors = 0;
    
    /* Force single thread execution */
    omp_set_num_threads(1);
    
    start_time = omp_get_wtime();
    
    for (i = 1; i <= number; ++i)
    {
        if ((number % i) == 0)
        {
            sum_divisors += i;
        }
    }
    
    end_time = omp_get_wtime();
    elapsed = end_time - start_time;
    
    printf("%-10ld %-12ld %-15ld %-12.6f\n", (size_t)1, number, sum_divisors, elapsed);
}

/* clear; gd -g -o3 -fopenmp Threads100k.c -o ../bin/t100; ../bin/t100 */

int main()
{
    ex4_5();
    ex6();
    return 0;
}