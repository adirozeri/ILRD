
#include <pthread.h> /* pthread_create pthread_join */
#include <stdio.h> /* FILE SEEK_END SEEK_SET  */
#include <stdlib.h> /* free malloc qsort srand  */
#include <string.h> /* strcasecmp strlen memcpy  */

#define TOTAL_CHARS 128
#define READ_FAILURE -1
#define SUCCESS 0
#define DICT_PATH "/usr/share/dict/words"

#define CACHE_LINE_SIZE 64
#define THREADS 1

typedef struct ThreadParams
{
    void** data;
    size_t size;
    char padding[CACHE_LINE_SIZE - (sizeof(size_t) + sizeof(void**))];
} param_t;

typedef struct MergeParam
{
    char** list1;
    char** list2;
    char** aux;
    size_t size1;
    size_t size2;
} merge_param_t;

static int ReadDictionaryData(char** data);

static int ShuffleCompare(const void* p1, const void* p2)
{   
    (void)p1;  
    (void)p2; 
    return rand() & 1 ? 1 : -1;
}

static int StrCompare(const void* str1, const void* str2)
{
    return strcasecmp(*(const char**)str1, *(const char**)str2);
}

static int ReadDictionaryData(char** data)
{
    FILE* fp = NULL;
    char* buffer = NULL;
    long file_size = 0;
    size_t read_bytes = 0;
    size_t i = 0;
    size_t line_count = 0;

    fp = fopen(DICT_PATH, "r");
    if (NULL == fp)
    {
        return READ_FAILURE; 
    }
    
    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    
    buffer = (char*)malloc(file_size+ 1);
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
    buffer[file_size] = '\0';

    *data = buffer;
    
    for (i = 0; i < (size_t)file_size; ++i)
    {
        if (buffer[i] == '\n')
        {
            ++line_count;
        }
    }
 
    return line_count;
}

void* ThreadSort(void* param)
{
    param_t* thread_param = (param_t*)param;
    qsort(thread_param->data, thread_param->size, sizeof(void*), StrCompare);
    return NULL;
}

void* ThreadMerge(void* param)
{
    size_t new_place = 0;
    size_t size1 = 0;
    size_t size2 = 0;
    char* s1;
    char* s2;
    int list1_is_smaller = 0;

    merge_param_t* lists = (merge_param_t*)param;

    while ((size1 < lists->size1) && (size2 < lists->size2))
    {   
        s1 = lists->list1[size1];
        s2 =  lists->list2[size2];
        list1_is_smaller = strcasecmp(s1,s2);

        if(list1_is_smaller <= 0)
        {
            lists->aux[new_place] = lists->list1[size1];
            ++size1;
        }
        else
        {
            lists->aux[new_place] = lists->list2[size2];
            ++size2;
        }
        ++new_place;

    }

    while (size1 < lists->size1)
    {
        lists->aux[new_place] = lists->list1[size1];
        ++size1;
        ++new_place;
    }
    
    while (size2 < lists->size2)
    {
        s2 = lists->list2[size2];

        lists->aux[new_place] = s2;
        ++size2;
        ++new_place;
    }
    return NULL;
}

void ShufflePointers(void)
{
    size_t batch_size = 0;
    char* data = NULL;
    size_t total_lines = 0;
    char** word_pointers;
    char** word_pointers_multiple;
    char** aux;
    size_t copies = 4;
    size_t total_chars = 0;
    size_t i = 0;
    size_t j = 0;
    pthread_t threads[THREADS];
    param_t params[THREADS];
    size_t total_size = 0;
    size_t level = 0;
    size_t chunk_size = 0;
    merge_param_t merge_params[THREADS];
    size_t active_threads = 0;
    size_t total_threads = 0;

    /* reading dictionary */
    total_lines = ReadDictionaryData(&data);

    total_lines +=0;
    
    word_pointers = malloc(total_lines * sizeof(void*));
    if (NULL == word_pointers)
    {
        free(data);
        return;
    }
    
    word_pointers_multiple = malloc(total_lines * sizeof(void*) * copies);
    if (NULL == word_pointers_multiple)
    {
        free(word_pointers);
        free(data);
        return;
    }
    
    aux = malloc(total_lines * sizeof(void*) * copies);
    if (NULL == aux)
    {
        free(word_pointers_multiple);
        free(word_pointers);
        free(data);
        return;
    }
    /* saving words as pinters */
    total_chars = strlen(data);
    word_pointers[0] = data;

    j = 1;
    for (i = 0; i < total_chars; ++i)
    {
        if ((i != total_chars - 1) && (*(data + i) == '\n'))
        {
            word_pointers[j] = data + i + 1;
            ++j;
        }
    }
    for (i = 0; i < total_chars; ++i)
    {
        if (data[i] == '\n')
        {
            data[i] = '\0';
        }
    }
    
    /* duplicating */
    for (i = 0; i < copies; ++i)
    {
        memcpy(word_pointers_multiple + (total_lines * i), word_pointers, total_lines * sizeof(void*));
    }

    /* mixing up */
    srand((unsigned int)time(NULL));

    qsort(word_pointers_multiple, total_lines * copies, sizeof(void*), ShuffleCompare);
    batch_size = ((total_lines * copies) / THREADS) + 1;

    /* starting sort */
    /* sorting each batch */
    j=0;
    for (i = 0; i < THREADS; ++i)
    {
        params[i].data = (void**)(word_pointers_multiple + (i * batch_size));
    
        if (i == THREADS - 1)
        {
            params[i].size = total_lines * copies - (batch_size * (THREADS - 1));
        }
        else
        {
            params[i].size = batch_size;
        }
    }

    for (i = 0; i < THREADS; ++i)
    {
        pthread_create(&threads[i], NULL, ThreadSort, &params[i]);
    }

    for (i = 0; i < THREADS; ++i)
    {
        pthread_join(threads[i], NULL);
    }
    
    /* merging sorted batches */
    level = 1;
    total_size = total_lines * copies;
    chunk_size = batch_size;
    total_threads = THREADS;

    while (1 < total_threads)
    {   
        active_threads = total_threads / 2;

        for (i = 0; i < active_threads ; ++i)
        {
            merge_params[i].list1 = word_pointers_multiple + (2 * i * chunk_size);
            merge_params[i].list2 = word_pointers_multiple + ((2 * i + 1) * chunk_size);
            merge_params[i].aux = aux + (2 * i * chunk_size);
            merge_params[i].size1 = chunk_size;
            if ((i == active_threads - 1))
            {
                  merge_params[i].size2 = total_size - ((2 * i + 1) * chunk_size);
            }
            else
            {
                  merge_params[i].size2 = chunk_size;
            }
        }

        for (i = 0; i < active_threads; ++i)
        {   
            pthread_create(&threads[i], NULL, ThreadMerge, &merge_params[i]);
        }

        for (i = 0; i < active_threads; ++i)
        {
            pthread_join(threads[i], NULL);
        }
        
        total_threads = active_threads;
        level *= 2;
        chunk_size = batch_size * level;
        memcpy(word_pointers_multiple, aux, total_size * sizeof(char*));
    }

    free(aux);
    free(word_pointers_multiple);
    free(word_pointers);
    free(data);
}

