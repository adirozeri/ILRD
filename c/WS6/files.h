#ifndef __FILES_H__
#define __FILES_H__

#include <stdio.h>

typedef enum {
    SUCCESS = 0,
    EXIT = 1,
    ERROR = -1
} operation_status_t;

typedef int (*cmp_func_t)(const char*, const char*);
typedef operation_status_t (*opr_func_t)(const char*, const char*);

typedef struct {
    const char* cmp_string;
    const cmp_func_t compare;
    const opr_func_t operation;
} logger_handler_t;

void PrintWithStructArray();
int Logger(const char* filename);

#endif /*__FILES_H__*/