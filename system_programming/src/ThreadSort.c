#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ThreadSort.h"

#define TOTAL_CHARS 128
#define READ_FAILURE -1
#define SUCCESS 0
#define DICT_PATH "/usr/share/dict/words"
#define CACHE_LINE_SIZE 64

typedef struct ThreadParams
{
    char* data;
    size_t* count_array;
    size_t start;
    size_t end;
    char padding[CACHE_LINE_SIZE]; 
} param_t;

static void* ThreadCounter(void* param)
{
    param_t* t_params = (param_t*)param;
    size_t i = 0;
    unsigned char c = 0;
    
    for (i = t_params->start; i < t_params->end; ++i)
    {   
        c = t_params->data[i];
        ++(t_params->count_array[c]);
    }

    return NULL;
}
static int ReadDictionaryData(char** data, int* total_size, size_t copies)
{
    FILE* fp = NULL;
    char* buffer = NULL;
    char* filtered = NULL;
    long file_size = 0;
    size_t read_bytes = 0;
    size_t i = 0;
    size_t filtered_size = 0;

    fp = fopen(DICT_PATH, "r");
    if (NULL == fp)
    {
        return READ_FAILURE; 
    }
    
    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    
    buffer = (char*)malloc(file_size);
    if (NULL == buffer)
    {
        fclose(fp);
        return READ_FAILURE;
    }
    
    read_bytes = fread(buffer, 1, file_size, fp);
    fclose(fp);
    
    if (read_bytes != (size_t)file_size)
    {
        free(buffer);
        return READ_FAILURE;
    }
    
    filtered = (char*)malloc(file_size);
    if (NULL == filtered)
    {
        free(buffer);
        return READ_FAILURE;
    }
    
    for (i = 0; i < (size_t)file_size; ++i)
    {
        if ((buffer[i] >= 'a' && buffer[i] <= 'z') || 
            (buffer[i] >= 'A' && buffer[i] <= 'Z'))
        {
            filtered[filtered_size] = buffer[i];
            ++filtered_size;
        }
    }
    
    free(buffer);
    
    *data = (char*)malloc(filtered_size * copies);
    if (NULL == *data)
    {
        free(filtered);
        return READ_FAILURE;
    }
    
    for (i = 0; i < copies; ++i)
    {
        memcpy(*data + (i * filtered_size), filtered, filtered_size);
    }
    
    free(filtered);
    *total_size = filtered_size * copies;
    return SUCCESS;
}


void CountingSort(char** sorted_array, size_t num_threads, size_t num_copies)
{
    pthread_t* threads;
    size_t** counting_multiarray;
    size_t count_array[TOTAL_CHARS] = {0};
    size_t running_index = 0;
    size_t i = 0;
    size_t j = 0;
    int size = 0;
    size_t batch_size = 0;
    param_t* param;
    clock_t create_start = 0;
    clock_t create_end = 0;
    clock_t merge_start = 0;
    clock_t merge_end = 0;
    char* data;
    clock_t start_t = 0;
	clock_t end_t = 0;

    threads = malloc(num_threads * sizeof(pthread_t));
    counting_multiarray = malloc(num_threads * sizeof(size_t*));
    param = malloc(num_threads * sizeof(param_t));


    ReadDictionaryData(&data, &size, num_copies);
    if (READ_FAILURE == size)
    {
        return ;
    }
    batch_size = size / num_threads;
    *sorted_array = malloc(size * sizeof(char));
    if (NULL == *sorted_array)
    {
        printf("Malloc failure\n");
        return ;
    }

    for (i = 0; i < num_threads; ++i)
    {
        counting_multiarray[i] = malloc(TOTAL_CHARS * sizeof(size_t) + CACHE_LINE_SIZE);
    }
    
    for (i = 0; i < num_threads; ++i)
    {   
        param[i].count_array = counting_multiarray[i];
        for(j = 0; j < TOTAL_CHARS; ++j)
        {
            param[i].count_array[j] = 0;
        }
        param[i].data = data;
        
        param[i].start = i * batch_size;
        param[i].end = (i + 1) * batch_size;
        
    }

    start_t = clock();
	create_start = clock();

    for (i = 0; i < num_threads; ++i)
    {   
        pthread_create(&threads[i], NULL, ThreadCounter, &param[i]);
    }
    
    for (i = 0; i < num_threads; ++i)
    {
        pthread_join(threads[i], NULL);
    }
    create_end = clock();

    merge_start = clock();

    for (j = 0; j < TOTAL_CHARS; ++j)
    {
        for (i = 0; i < num_threads; ++i)
        {
            count_array[j] += param[i].count_array[j];
        }
    }
    merge_end = clock();
    end_t = clock();

    for (i = 0; i < TOTAL_CHARS; ++i)
    {
        while (count_array[i] > 0)
        {
            (*sorted_array)[running_index] = (char)i;
            --count_array[i];
            ++running_index;
        }
    }
    

	printf("Num_threads = %ld\tnumber_copies = %ld\ttotal size = %d\n", num_threads, num_copies, size);
    printf("----------------------------------------------------------------------\n");
    printf("Thread work time\t%f\n", (double)(create_end - create_start) / CLOCKS_PER_SEC);
    printf("Merge time\t\t%f\n", (double)(merge_end - merge_start) / CLOCKS_PER_SEC);
    printf("Total time taken\t%f\n", (double)(end_t - start_t) / CLOCKS_PER_SEC );

    for (i = 0; i < num_threads; ++i)
    {
        free(param[i].count_array);
    }
    
    free(data);

    /* for(i = 0; i < size; ++i)
    {
        printf("%c", (*sorted_array)[i]);
    } */
    

    
    free(*sorted_array);
    free(threads);
    free(counting_multiarray);

    free(param);

}