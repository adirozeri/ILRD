<<<<<<< HEAD
#include <stdio.h>/* getchar() scanf() printf() */

#include "Functions.h"

typedef void (*funcs)(void);

void KeyboardInputIf();
void KeyboardInputSwitch();
void KeyboardInputLUT();

int KeyboardInput()
{
	int choice = 0;
	
	printf("select how to run:\n");
	printf("1 - using ifelse\n");
	printf("2 - using switch\n");
	printf("3 - using LUT\n");
	
	scanf("%d", &choice);
	
	switch (choice)
	{
		case 1:
			KeyboardInputIf();
			break;
		case 2:
			KeyboardInputSwitch();
			break;
		case 3:
			KeyboardInputLUT();
			break;
		default:
			printf("Wrong selection\n");
	}
	return 0;
}

void KeyboardInputIf()
{
	char ch;
	printf("If started\n");


	while (ch != 27)
	{
		scanf("%c", &ch);
		if (ch == 'A')
		{
			printf("A-Pressed\n");
		}
		else if (ch == 'T')
		{
			printf("T-Pressed\n");
		}
		/*while (getchar() != '\n');*/
		
	}
}

void KeyboardInputSwitch()
{
	char ch = 0;
	/*while (getchar() != '\n');*/
	printf("Switch started\n");

	while (ch != 27)
	{
		scanf("%c", &ch);
		switch (ch)
		{
			case 'A':
				printf("A-Pressed\n");
				break;
			case 'T':
				printf("T-Pressed\n");
				break;			
			default:
				continue;
		}
		/*while (getchar() != '\n');*/
	}
}

void printA()
{
	printf("A-Pressed\n");
}

void printT()
{
	printf("T-Pressed\n");
}
void ESC()
{
	printf("\n");
}
	
void KeyboardInputLUT()
{
	char ch;
	funcs func_arr[256] = {NULL};
	
	func_arr['A'] = printA;
	func_arr['T'] = printT;
	func_arr[27] = ESC;

	printf("LUT started\n");
	scanf("%c", &ch);
	
	while (ch != 27)
	{
		if (func_arr[(unsigned char)ch] != NULL)
        {
            func_arr[(unsigned char)ch]();
        }
		ch = getchar();

	}
}
=======
#include <stdio.h>/* getchar() scanf() printf() */

#include "Functions.h"

typedef void (*funcs)(void);

void KeyboardInputIf();
void KeyboardInputSwitch();
void KeyboardInputLUT();

int KeyboardInput()
{
	int choice = 0;
	
	printf("select how to run:\n");
	printf("1 - using ifelse\n");
	printf("2 - using switch\n");
	printf("3 - using LUT\n");
	
	scanf("%d", &choice);
	
	switch (choice)
	{
		case 1:
			KeyboardInputIf();
			break;
		case 2:
			KeyboardInputSwitch();
			break;
		case 3:
			KeyboardInputLUT();
			break;
		default:
			printf("Wrong selection\n");
	}
	return 0;
}

void KeyboardInputIf()
{
	char ch;
	printf("If started\n");

	while (ch != 27)
	{
		scanf("%c", &ch);
		if (ch == 'A')
		{
			printf("A-Pressed\n");
		}
		else if (ch == 'T')
		{
			printf("T-Pressed\n");
		}
	}
}

void KeyboardInputSwitch()
{
	char ch = 0;
	printf("Switch started\n");

	while (ch != 27)
	{
		scanf("%c", &ch);
		switch (ch)
		{
			case 'A':
				printf("A-Pressed\n");
				break;
			case 'T':
				printf("T-Pressed\n");
				break;			
			default:
				continue;
		}
	}
}

void printA()
{
	printf("A-Pressed\n");
}

void printT()
{
	printf("T-Pressed\n");
}
void ESC()
{
	printf("\n");
}
	
void KeyboardInputLUT()
{
	char ch;
	funcs func_arr[256] = {NULL};
	
	func_arr['A'] = printA;
	func_arr['T'] = printT;
	func_arr[27] = ESC;

	printf("LUT started\n");
	scanf("%c", &ch);
	
	while (ch != 27)
	{
		if (func_arr[(unsigned char)ch] != NULL)
        {
            func_arr[(unsigned char)ch]();
        }
		ch = getchar();
	}
}
>>>>>>> main
