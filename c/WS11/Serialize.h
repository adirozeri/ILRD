#ifndef __SERIALIZE_H__
#define __SERIALIZE_H__

#include <stdio.h> /* FILE*, fread, fwrite*/

#define NAME_SIZE 30
typedef struct {
    float sociology;
    float psychology;
    float literature;
    float bible_studies;
    float geography;
    float art;
} humane_grades_t;

typedef struct {
    float physics;
    float math;
    float comp_science;
    float chemistry;
} real_grades_t;

typedef struct {
    humane_grades_t humane;
    real_grades_t real;
    float sport_grade;
} grades_t;

typedef struct student
{
    char first_name[NAME_SIZE];
    char last_name[NAME_SIZE]; 
    grades_t grades; 
} student_t;

int WriteStudentToFile(student_t* student, const char* filename);

int ReadStudentFromFile(student_t* student, const char* filename);

#endif /*__SERIALIZE_H__*/