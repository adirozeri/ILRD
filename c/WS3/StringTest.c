#include "String.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static int HaveSameSign(int int1, int int2)
{
	if (int1 == 0 && int2 == 0) return 1;
	if (int1 * int2 > 0 ) return 1;
	return 0;
}

static size_t ArrSize(char* arr[])
{
	size_t arr_size;
	
	arr_size = 0;
	while (strcmp(arr[arr_size], "EOARR"))
	{
			++arr_size;
	}
	
	return arr_size;
}
/*
static size_t ChArrCmp(char arr1[], char arr2[], size_t arr1_size, size_t arr2_size)
{
	size_t i;
	
	if (arr1_size != arr2_size)
	{
		return 0;
	}
	
	for (i = 0; i < arr1_size; ++i)
	{
		if (arr1[i] != arr2[i])
		{
			return 0;
		}
	}
	
	return 1;

}
*/

void TestStrLen()
{
	int func_return;
	size_t i, tests_size, failed_tests;
	
	char* str1_strings[] = {"","a\0","a","aa","ab"," ","111111111111111111111111111111111111111111111111111111111111111111111","d","#$F","R\ng","\b\n\r%","EOARR"};
	int expected[] = {0,1,1,2,2,1,72,1,3,3,4};
	failed_tests = 0;
	tests_size = 0;
	
	tests_size = ArrSize(str1_strings);
	printf("######################StrLen##########################\n");
	printf("total test = %ld\n", tests_size);
	for (i = 0; i < tests_size; ++i)
	{
		func_return = StrLen(str1_strings[i]);
		if (HaveSameSign(func_return, expected[i]) != 1)
		{
		printf("StrLen: str1 = %s, function return = %d, expected value = %d\n", str1_strings[i], func_return, expected[i]);
		
		}
	}
	printf("total failed tests = %ld\n", failed_tests);

}
void TestStrCmp()
{
	
	int func_return;
	size_t i, tests_size, failed_tests;
	
	char* str1_strings[] = {"a","aa","Ab","","d","#$F","R\ng","\b\n\r%","EOARR"};
	char* str2_strings[] = {"a","aC","ba","a","","#$F$","R\ng\b","\b\n\r"};
	int expected[] = {0,1,-1,-1,1,-1,-1,1};
	failed_tests = 0;
	tests_size = 0;

	
	tests_size = ArrSize(str1_strings);
	
	printf("######################StrCmp##########################\n");
	printf("total test = %ld\n", tests_size);
	for (i = 0; i < tests_size; ++i)
	{
		func_return = StrCmp(str1_strings[i], str2_strings[i]);
		if (HaveSameSign(func_return, expected[i]) != 1)
		{
		printf("StrCmp: str1 = %s, str2 = %s, function return = %d, expected value = %d\n", str1_strings[i], str2_strings[i], func_return, expected[i]);
		++failed_tests;		
		}
	}
	printf("total failed tests = %ld\n", failed_tests);
		
	
}
void TestStrCpy()
{
	char *func_return;
	size_t i, tests_size, failed_tests;
	char *str2_string;
	char *str1_strings[] = {"1234","1234","1234","fewD","|ASDds/asd\\sdf \"","\\g\\g\b\b\b\b","EOARR"};

	failed_tests = 0;
	tests_size = 0;
	
	tests_size = ArrSize(str1_strings);

	printf("######################StrCpy##########################\n");
	printf("total test = %ld\n", tests_size);
	
	for (i = 0; i < tests_size; ++i)
	{
		
		str2_string = (char *)malloc(StrLen(str1_strings[i])+1);
		
		func_return = StrCpy(str2_string, str1_strings[i]);
		if (StrCmp(func_return, str1_strings[i]) != 0)
		{
			printf("StrCpy: Copy is wrong for: str1 = %s, function return = %s\n", str1_strings[i], func_return);
			printf("src size = %ld", StrLen(str1_strings[i]));
			printf("dst size = %ld", StrLen(func_return));
		}
		if (StrCmp(func_return, str2_string) != 0)
		{
			printf("StrCpy: dest and returned dests are not the same for: str2_string = %p, function return = %p\n", str2_string, func_return); 
		}
		free(str2_string);
	}
	printf("total failed tests = %ld\n", failed_tests);
}
/*
void TestStrNCpy()
{
	char*  func_return, *func_return1;
	size_t i, tests_size, failed_tests;
	
	char* src[] = {"56789","5678","567","","56789","EOARR"};
	char dest[][10] = {
						{'1','2','3','4'},
						{'1','2','3','4'},
						{'1','2','3','4'},
						{'1','2','3','4'},
						{'1','2','3'}
						};
	size_t d_size[] = {4,4,4,4,3};
	char expected[][10] = {
							{'5','6','7','8'},
							{'5','6','7','8'},
							{'5','6','7','\0'},
							{'\0','\0','\0','\0'},
							{'5','6','7'}
							};

	failed_tests = 0;
	tests_size = 0;
	
	tests_size = ArrSize(src);

	printf("######################StrNCpy##########################\n");

	printf("total test = %ld\n", tests_size);

	for (i = 0; i < tests_size; ++i)
	{


		printf("%s %s %ld\n",dest[i], src[i], n_bytes_array[i]);


		func_return = StrNCpy(dest[i], src[i], d_size[i]);
		
		if (ChArrCmp(func_return, expected[i]) != 0)
		{
			printf("StrNCpy: Copy is wrong for"): src = %s, dest = %s, n_bytes = %ld, function return = %s\n", src[i], dest[i], n_bytes_array[i], func_return);

		}

		if (StrCmp(func_return, dest[i]) != 0)
		{
			printf("StrNCpy: dest and returned dests are not the same for: str2_string = %p, function return = %p\n", dest[i], func_return); 
		}

	}
	
	printf("total failed tests = %ld\n", failed_tests);
}
*/
void TestStrNCmp()
{
	int func_return;
	size_t i, tests_size, failed_tests;
	
	char* str1_strings[] = {"1234","1234","1234","fewD","EOARR"};
	char* str2_strings[] = {"123","132","1111","fewd"};
	size_t n_bytes_array[] = {2,2,2,3};
	int expected[] = {0,-1,1,-1};
	failed_tests = 0;
	tests_size = 0;
	
	tests_size = ArrSize(str1_strings);

	printf("######################StrNCmp##########################\n");
	printf("total test = %ld\n", tests_size);
	for (i = 0; i < tests_size; ++i)
	{
		func_return = StrNCmp(str1_strings[i], str2_strings[i], n_bytes_array[i]);
		if (HaveSameSign(func_return, expected[i]) != 1)
		{
			printf("StrNCmp: str1 = %s, str2 = %s, function return = %d, expected value = %d\n", str1_strings[i], str2_strings[i], func_return, expected[i]);
			++failed_tests;
		}
	}
	printf("total failed tests = %ld\n", failed_tests);
	
	
}

void TestStrCaseCmp()
{
	
	int func_return;
	size_t i, tests_size, failed_tests;
	
	char* str1_strings[] = {"abc","aAc","aaC","aCb","" ,"d","#$f" ,"R\ng"   ,"\b\n\rA","EOARR"};
	char* str2_strings[] = {"abc","aac","acc","bCa","a","" ,"#$F" ,"r\ng\b" ,"\b\n\ra"};
	int expected[] = {0,0,-1,-1,-1,1,0,-1,0};
	failed_tests = 0;
	tests_size = 0;

	
	tests_size = ArrSize(str1_strings);
	
	printf("######################StrCaseCmp##########################\n");
	printf("total test = %ld\n", tests_size);
	for (i = 0; i < tests_size; ++i)
	{
		func_return = StrCaseCmp(str1_strings[i], str2_strings[i]);
		if (HaveSameSign(func_return, expected[i]) != 1)
		{
		printf("StrCaseCmp: str1 = %s, str2 = %s, function return = %d, expected value = %d\n", str1_strings[i], str2_strings[i], func_return, expected[i]);
		
		}
	}
	printf("total failed tests = %ld\n", failed_tests);
		
	
}
void TestStrDup()
{
	char *func_return;
	size_t i, tests_size, failed_tests;
	char *str1_strings[] = {
							"a9FzQ2",
							"XxYyZz123!?",
							"mmnOOPqqR",
							"pQ9\nrS8\nTt",
							"\tSFDH34f?SDFf43g\t",
							"!!__//\\\\==",
							"\"QaZ<>WsX\"",
							"  F#GAwf32   W%sdfG ",
							"",
							"ZZyy@@##$$%%^^&&**",
							"EOARR"
							};
	failed_tests = 0;
	tests_size = 0;
	
	tests_size = ArrSize(str1_strings);

	printf("######################StStrDuprCpy##########################\n");
	printf("total test = %ld\n", tests_size);
	
	for (i = 0; i < tests_size; ++i)
	{
				
		func_return = StrDup(str1_strings[i]);
		if (StrCmp(func_return, str1_strings[i]) != 0)
		{
			printf("StrDup: Copy is wrong for: original string = %s, return string = %s\n", str1_strings[i], func_return);
			printf("src size = %ld", StrLen(str1_strings[i]));
			printf("dst size = %ld", StrLen(func_return));
		}
		if (StrCmp(func_return, str1_strings[i]) != 0)
		{
			printf("StrDup: dest and returned dests are not the same for: original string = %p, return string = %p\n", str1_strings[i], func_return); 
		}
		free(func_return);

	}
	printf("total failed tests = %ld\n", failed_tests);
}

void TestStrNCat()
{
	char *test1, *test2, *test3, *test4, *test5;
	char *expected1, *expected2, *expected3, *expected4, *expected5;
	size_t failed_tests;
	
	char src1[100] = "1234";/*this after and only first n1 chars*/
	char dest1[100] = "5678";/*this first*/
	size_t n1 = 3;

	char src2[100] = "1234";
	char dest2[100] = "1234";
	size_t n2 = 5;
		
	char src3[100] = "12";
	char dest3[100] = "1234";
	size_t n3 = 3;
		
	char src4[100] = "12";
	char dest4[100] = "1234";
	size_t n4 = 6;
		
	char src5[100] = "1234";
	char dest5[100] = "1234";
	size_t n5 = 7;

	
	test1 = StrNCat(dest1, src1, n1);
	test2 = StrNCat(dest2, src2, n2);
	test3 = StrNCat(dest3, src3, n3);
	test4 = StrNCat(dest4, src4, n4);
	test5 = StrNCat(dest5, src5, n5);
	
	expected1 = "5678123";
	expected2 = "12341234";
	expected3 = "123412";
	expected4 = "123412";
	expected5 = "12341234";
	
	failed_tests = 0;
	printf("######################StrNCat##########################\n");
	if (StrCmp(expected1, test1) != 0){++failed_tests;printf("test1 = %s, expected1 = %s\n", test1, expected1);}
	if (StrCmp(expected2, test2) != 0){++failed_tests;printf("test2 = %s, expected2 = %s\n", test2, expected2);}
	if (StrCmp(expected3, test3) != 0){++failed_tests;printf("test3 = %s, expected3 = %s\n", test3, expected3);}
	if (StrCmp(expected4, test4) != 0){++failed_tests;printf("test4 = %s, expected4 = %s\n", test4, expected4);}
	if (StrCmp(expected5, test5) != 0){++failed_tests;printf("test5 = %s, expected5 = %s\n", test5, expected5);}
	printf("total failed tests = %ld\n", failed_tests);


	
}

void TestStrSpn()
{
	char* acc = "123";
	char *str = "12343423412341234";
	printf("%ld\n",StrSpn(str, acc));
}

void TestStrNCpy() 
{
	size_t dest_size = 4;
	const char *src1 = "123";
	const char *src2 = "123456";
	char dest1[4] = "aaaa";
	char dest2[6] = "aaaa";
		
	printf("|%s|\n",StrNCpy(dest1, src1, dest_size));
	printf("|%s|\n",StrNCpy(dest2, src2, 7));
}

void TestStrChr() 
{
	const char *src2 = "123456";
	char ch1 = '1';
	char ch2 = '2';
	char ch3 = '3';
	char ch4 = '4';
	char ch_none = '7';
	
	printf("%s\n",StrChr(src2, ch1));
	printf("%s\n",StrChr(src2, ch2));
	printf("%s\n",StrChr(src2, ch3));
	printf("%s\n",StrChr(src2, ch4));
	printf("%s\n",StrChr(src2, ch_none));
}

void TestStrCat() 
{
	char *test1, *test2, *test3, *test4, *test5;
	char *expected1, *expected2, *expected3, *expected4, *expected5;
	size_t failed_tests;
	
	char src1[100] = "1234";/*this after and only first n1 chars*/
	char dest1[100] = "5678";/*this first*/

	char src2[100] = "12345";
	char dest2[100] = "1234";
		
	char src3[100] = "12";
	char dest3[100] = "1234";
		
	char src4[100] = "12";
	char dest4[100] = "1234";
		
	char src5[100] = "1234";
	char dest5[100] = "1234";

	
	test1 = StrCat(dest1, src1);
	test2 = StrCat(dest2, src2);
	test3 = StrCat(dest3, src3);
	test4 = StrCat(dest4, src4);
	test5 = StrCat(dest5, src5);
	
	expected1 = "56781234";
	expected2 = "123412345";
	expected3 = "123412";
	expected4 = "123412";
	expected5 = "12341234";
	
	failed_tests = 0;
	printf("######################StrCat##########################\n");
	if (StrCmp(expected1, test1) != 0){++failed_tests;printf("test1 = %s, expected1 = %s\n", test1, expected1);}
	if (StrCmp(expected2, test2) != 0){++failed_tests;printf("test2 = %s, expected2 = %s\n", test2, expected2);}
	if (StrCmp(expected3, test3) != 0){++failed_tests;printf("test3 = %s, expected3 = %s\n", test3, expected3);}
	if (StrCmp(expected4, test4) != 0){++failed_tests;printf("test4 = %s, expected4 = %s\n", test4, expected4);}
	if (StrCmp(expected5, test5) != 0){++failed_tests;printf("test5 = %s, expected5 = %s\n", test5, expected5);}
	printf("total failed tests = %ld\n", failed_tests);

}

void TestStrStr() /*TBD*/
{
	const char *haystack = "123456789";
	const char *needle1 = "234";
	const char *needle2 = "";
	const char *needle3 = "a";
	
	printf("%s \n",StrNCmp(haystack, needle1, 3));
	/*
	printf("%s\n",StrStr(haystack, needle1));
	printf("%s\n",StrStr(haystack, needle2));
	printf("%s\n",StrStr(haystack, needle3));
	*/
}
int main()
{
	/*
	TestStrNCpy();
	*/
	
	/*
	TestStrCpy();
	TestStrLen();
	TestStrCmp();
	TestStrCaseCmp();
	TestStrDup();
	TestStrSpn();
	TestStrNCpy();
	TestStrChr();
	TestStrNCat();
	TestStrCat();
	
	TestStrStr();
	*/
	TestStrNCmp();



	
	return 1;
}

/*
clear; gd String.c StringTest.c -o Strings.out;  ./Strings.out
*/

