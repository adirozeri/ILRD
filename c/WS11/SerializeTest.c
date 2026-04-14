#include "Serialize.h"
#include <string.h> /* strcmp() */

#define EPSILON 0.0001
#define IS_FLOAT_QUALES(a,b) -EPSILON <= ((b)-(a)) && ((b)-(a)) <= EPSILON


#define HUMANE_GRADE(student, course) student.grades.humane.course
#define REAL_GRADE(student, course) student.grades.real.course
#define SPORT_GRADE(student) student.grades.sport_grade

size_t StructSize(student_t* student);
const humane_grades_t h_grades = {70.1, 70.2, 70.3, 70.4, 70.5, 70.6};
const real_grades_t r_grades = {80.1, 80.2, 80.3, 80.4};
const float sport_grade = 90.1;
const grades_t all_grades = {h_grades, r_grades, sport_grade};
student_t student1 = {"Adir", "456", all_grades};
student_t student2;


void TestCopy()
{
	char* filename = "serializetxt.bin";
	WriteStudentToFile(&student1, filename);
	
	ReadStudentFromFile(&student2, "serializetxt.bin");
	
	printf("soc equal - %d\n",IS_FLOAT_QUALES(HUMANE_GRADE(student1, sociology),HUMANE_GRADE(student2, sociology)));
	printf("psy equal - %d\n",IS_FLOAT_QUALES(HUMANE_GRADE(student1, psychology),HUMANE_GRADE(student2, psychology)));
	printf("lit equal - %d\n",IS_FLOAT_QUALES(HUMANE_GRADE(student1, literature),HUMANE_GRADE(student2, literature)));
	printf("bib equal - %d\n",IS_FLOAT_QUALES(HUMANE_GRADE(student1, bible_studies),HUMANE_GRADE(student2, bible_studies)));
	printf("geo equal - %d\n",IS_FLOAT_QUALES(HUMANE_GRADE(student1, geography),HUMANE_GRADE(student2, geography)));
	printf("art equal - %d\n",IS_FLOAT_QUALES(HUMANE_GRADE(student1, art),HUMANE_GRADE(student2, art)));
	
	printf("phys equal - %d\n",IS_FLOAT_QUALES(REAL_GRADE(student1, physics),REAL_GRADE(student2, physics)));
	printf("math equal - %d\n",IS_FLOAT_QUALES(REAL_GRADE(student1, math),REAL_GRADE(student2, math)));
	printf("comp equal - %d\n",IS_FLOAT_QUALES(REAL_GRADE(student1, comp_science),REAL_GRADE(student2, comp_science)));
	printf("chem equal - %d\n",IS_FLOAT_QUALES(REAL_GRADE(student1, chemistry),REAL_GRADE(student2, chemistry)));
	
	printf("spor equal - %d\n",IS_FLOAT_QUALES(SPORT_GRADE(student1),SPORT_GRADE(student2)));
	
	printf("first_name equal - %d (zero for equality)\n", strcmp(student1.first_name, student2.first_name));
	printf("last_name equal - %d (zero for equality)\n", strcmp(student1.last_name, student2.last_name));
	
	
}



int main()
{
	TestCopy();
	
	return 1;
}
