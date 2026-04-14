/******************************************************************************
File: Serialize.c 
Name: Adir Ozeri
Reviewer: Roi Calderon
Date: 28/9/25
******************************************************************************/
#include "Serialize.h"

#include <string.h> /* strlen() */

#define CHECK_IO_RESULT(n) \
    do { \
        if (1 != (n)) \
        { \
            return FAILURE; \
        } \
    } while (0)
		
#define FAILURE -1
#define SUCCESS 0

FILE *f_p;

/* Writes student first and last name to binary file */
static int WriteName(student_t* student);

/* Writes student real science grades to binary file */
static int WriteReal(student_t* student);

/* Writes student humanities grades to binary file */
static int WriteHumane(student_t* student);

/* Writes student sport grade to binary file */
static int WriteSport(student_t* student);

/* Reads student first and last name from binary file */
static int ReadName(student_t* student);

/* Reads student real science grades from binary file */
static int ReadReal(student_t* student);

/* Reads student humanities grades from binary file */
static int ReadHumane(student_t* student);

/* Reads student sport grade from binary file */
static int ReadSport(student_t* student);


static int WriteName(student_t* student)
{
	size_t first_name_size, last_name_size;

	size_t n = 0;
	if (NULL == student || NULL == f_p)
    {
        return FAILURE;
    }
	
	first_name_size = strlen(student->first_name);

	last_name_size = strlen(student->last_name);
	
	n = fwrite(&first_name_size, sizeof(size_t), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fwrite(student->first_name, first_name_size, 1 , f_p);
	CHECK_IO_RESULT(n);
	
	n = fwrite(&last_name_size, sizeof(size_t), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fwrite(student->last_name, last_name_size, 1, f_p);
	CHECK_IO_RESULT(n);
	
	return SUCCESS;
}

static int WriteReal(student_t* student)
{

	size_t n = 0;
	if (NULL == student || NULL == f_p)
    {
        return FAILURE;
    }
	
	n = fwrite(&(student->grades.real.physics), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fwrite(&(student->grades.real.math), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fwrite(&(student->grades.real.comp_science), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fwrite(&(student->grades.real.chemistry), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	

	return SUCCESS;
}

static int WriteHumane(student_t* student)
{

	size_t n = 0;	
	if (NULL == student || NULL == f_p)
    {
        return FAILURE;
    }

	n = fwrite(&(student->grades.humane.sociology), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fwrite(&(student->grades.humane.psychology), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fwrite(&(student->grades.humane.literature), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fwrite(&(student->grades.humane.bible_studies), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fwrite(&(student->grades.humane.geography), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fwrite(&(student->grades.humane.art), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	

	return SUCCESS;
}

static int WriteSport(student_t* student)
{
	size_t n = 0;		
	if (NULL == student || NULL == f_p)
    {
        return FAILURE;
    }

	
	n = fwrite(&(student->grades.sport_grade), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	
	return SUCCESS;
}


static int ReadName(student_t* student)
{
	size_t first_name_size = 0;
	size_t last_name_size = 0;
	size_t n = 0;
	
	if (NULL == student || NULL == f_p)
    {
        return FAILURE;
    }	

	n = fread(&first_name_size, sizeof(size_t), 1, f_p);
	CHECK_IO_RESULT(n);
	
	if (first_name_size >= sizeof(student->first_name))
    {
        return FAILURE;
    }
	
	n = fread(student->first_name, first_name_size, 1, f_p);
	CHECK_IO_RESULT(n);
	student->first_name[first_name_size] = '\0';


	n = fread(&last_name_size, sizeof(size_t), 1, f_p);
	CHECK_IO_RESULT(n);
	if (last_name_size >= sizeof(student->last_name))
    {
        return FAILURE;
    }
	
	n = fread(student->last_name, last_name_size, 1, f_p);
	CHECK_IO_RESULT(n);
	student->last_name[last_name_size] = '\0';


	return SUCCESS;
}

static int ReadReal(student_t* student)
{
	size_t n = 0;
	if (NULL == student || NULL == f_p)
    {
        return FAILURE;
    }	
	
	n = fread(&(student->grades.real.physics), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fread(&(student->grades.real.math), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fread(&(student->grades.real.comp_science), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fread(&(student->grades.real.chemistry), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	
	return SUCCESS; 
}

static int ReadHumane(student_t* student)
{

	size_t n = 0;		
	if (NULL == student || NULL == f_p)
    {
        return FAILURE;
    }
	n = fread(&(student->grades.humane.sociology), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fread(&(student->grades.humane.psychology), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fread(&(student->grades.humane.literature), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fread(&(student->grades.humane.bible_studies), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fread(&(student->grades.humane.geography), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	n = fread(&(student->grades.humane.art), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	
	return SUCCESS;
}

static int ReadSport(student_t* student)
{
	size_t n = 0;
	
	if (NULL == student || NULL == f_p)
    {
        return FAILURE;
    }
	
	n = fread(&(student->grades.sport_grade), sizeof(float), 1, f_p);
	CHECK_IO_RESULT(n);
	
	
	return SUCCESS;
}

/* Runs the static write functions. Manages the file open\write*/
int WriteStudentToFile(student_t* student, const char* filename)
{
	if (NULL == student || NULL == filename)
    {
        return FAILURE;
    }
	
	f_p = fopen(filename, "wb");
	if (f_p == NULL)
	{
		printf("write fopen failed");
	}
	
	if (SUCCESS != WriteName(student) || SUCCESS != WriteHumane(student) ||
        SUCCESS != WriteReal(student) || SUCCESS != WriteSport(student))
    {
        fclose(f_p);
        return FAILURE;
    }
	
	if (fclose(f_p) != SUCCESS)
	{
		printf("write fclose failed\n");
	}	
	f_p = NULL;
	
	return SUCCESS;
}


/* Runs the static read functions according to write order and put in correct students locations
Manages the file open\write*/
int ReadStudentFromFile(student_t* student, const char* filename)
{
	f_p = fopen(filename, "rb");
	if (f_p == NULL)
	{
		printf("read file fail");
	}
	
	if (SUCCESS != ReadName(student) || SUCCESS != ReadHumane(student) ||
        SUCCESS != ReadReal(student) || SUCCESS != ReadSport(student))
    {
        fclose(f_p);
        return FAILURE;
    }
	if (fclose(f_p) != SUCCESS)
	{
		printf("write fclose failed\n");
	}	
	f_p = NULL;

	return SUCCESS;
}

