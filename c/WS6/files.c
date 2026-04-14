/************************
* Author: Adir Ozeri
* Reviewer: Daniel N.
* Date: 16/09/2025
************************/
#include <stdio.h> /* getchar() scanf() printf() */
#include <string.h> /* strcmp() */
#include <stdlib.h> /* maloc() */
#include <errno.h> /* errno */

#include "files.h"
#define HANDLERS_ARRAY_SIZE 5

#define MAX_INPUT_LENGTH 300

#define CMD_REMOVE "-remove\n"
#define CMD_COUNT "-count\n" 
#define CMD_EXIT "-exit\n"
#define CMD_PREFIX_BEGINNING "<"

#define FILE_READ_MODE "r"
#define FILE_APPEND_MODE "a"
#define FILE_READ_WRITE_MODE "r+"
#define FILE_APPEND_PLUS_MODE "a+"

struct print_me_t
{
	int num;
	void (*func)(int);
};

void PrintValue(int val)
{
	printf("value in func is: %d\n", val);
}

void PrintWithStructArray()
{
	struct print_me_t print_arr[10];
	int i = 0;
	
	for (i = 0; i < 10; ++i)
	{
		print_arr[i].num = i;
		print_arr[i].func = PrintValue;
	}
	
	for (i = 0; i < 10; ++i)
	{
		print_arr[i].func(print_arr[i].num);
	}
	
	return;
}

operation_status_t Remove(const char* file_name, const char* string_from_user)
{
	(void)string_from_user;

    if (remove(file_name) != 0) 
	{
        if (errno == ENOENT)
		{
            return SUCCESS;
        }
		else
		{
            return ERROR;
        }
    }

	return ERROR;
}

operation_status_t Count(const char* file_name, const char* string_from_user)
{
	char curr_char;
	size_t count = 0;
	FILE* log_file = fopen(file_name, FILE_READ_MODE);
	
	(void)string_from_user;
	
	if (log_file == NULL)
	{
		printf("num of rows: 0\n");
        return SUCCESS; 
    }
	
	do
	{
		curr_char = fgetc(log_file);
		if (curr_char == '\n')
		{
			++count;
		}
	}
	while (curr_char != EOF);
		
	printf("num of rows: %ld\n", count);
	
	if (fclose(log_file) != 0)
	{
		return ERROR;
	}
	log_file = NULL;
	
	return SUCCESS;
}

operation_status_t Exit(const char* file_name, const char* string_from_user)
{
	(void)file_name;
	(void)string_from_user;
	
	return EXIT;
}

operation_status_t WriteEnd(const char* file_name, const char* string_from_user)
{
	FILE* log_file = NULL;
	(void)string_from_user;
	
	log_file = fopen(file_name, FILE_APPEND_MODE);
	if (log_file == NULL)
	{
        return ERROR; 
    }
	
	fprintf(log_file, "%s", string_from_user);
	
	if (fclose(log_file) != 0)
	{
		return ERROR;
	}
	log_file = NULL;
	
	return SUCCESS;
}

operation_status_t WriteBeginning(const char* file_name, const char* string_from_user)
{
	size_t file_size;
	char* content;
	FILE* log_file = NULL;
	
	if (*(string_from_user + 1)  == '\0')
	{
		return SUCCESS;
	}
	
	log_file = fopen(file_name,"r+");
	if (log_file == NULL)
	{
		log_file = fopen(file_name, "a");
		if (log_file == NULL)
		{
			return ERROR; 
		}
    }

	fseek(log_file, 0, SEEK_END);
    file_size = ftell(log_file);
	
	content = malloc(file_size+1);
	if (content == NULL)
	{
		return ERROR;
	}
	
	fseek(log_file, 0, SEEK_SET);
	fread(content, 1, file_size, log_file);
	content[file_size] = '\0';
	
	fseek(log_file, 0, SEEK_SET);
	fprintf(log_file, "%s", string_from_user + 1);
	fprintf(log_file, "%s", content);
	free(content);
	
	if (fclose(log_file) != 0)
	{
		return ERROR;
	}
	log_file = NULL;
	
	return SUCCESS;
}

int compare_func_file_start(const char* func_string, const char* string_from_user)
{
	if (string_from_user[0] == *func_string)
	{
		return 1;
	}
	
	return 0;
}

int compare_func(const char* func_string, const char* string_from_user)
{
	return (strcmp(string_from_user, func_string) == 0);
}

int compare_func_file_end(const char* func_string, const char* string_from_user)
{
	(void)func_string;
	
	if ((strcmp(string_from_user, CMD_REMOVE) == 0) ||
	(strcmp(string_from_user, CMD_COUNT) == 0) ||
	(strcmp(string_from_user, CMD_EXIT) == 0) ||
	(string_from_user[0] == CMD_PREFIX_BEGINNING[0]))
	{
		return 0;
	}
			
	return 1;
}

int Logger(const char* file_name)
{
	operation_status_t status;
	logger_handler_t handlers_arr[HANDLERS_ARRAY_SIZE] = 
	{	
		{CMD_REMOVE,compare_func, Remove},
		{CMD_COUNT,compare_func, Count},
		{CMD_EXIT,compare_func, Exit},
		{CMD_PREFIX_BEGINNING,compare_func_file_start, WriteBeginning},
		{"",compare_func_file_end, WriteEnd},
	};
	char string_from_user[MAX_INPUT_LENGTH];
	int i = 0;
	
	status = SUCCESS;
	while (status == SUCCESS)
	{
		printf("next line for logger: ");
		fgets(string_from_user, sizeof(string_from_user), stdin);
		for (i = 0; i < HANDLERS_ARRAY_SIZE; ++i)
		{
			if (1 == handlers_arr[i].compare(handlers_arr[i].cmp_string, string_from_user))
			{
				status = handlers_arr[i].operation(file_name, string_from_user);
			}
		}
	}
	return 0;
}