/******************************************************************************

File: Calculator.c
Name: Adir Ozeri
Date: 25-11-2025
Reviewer: Yehuda
******************************************************************************/
#include <assert.h> /* assert */
#include <string.h> /* strlen */
#include <stdlib.h> /* strtod */
#include <math.h> /* pow */
#include <errno.h> /*errno*/
#include "Calculator.h"
#include "Stack.h"

#define ASCII_SIZE 128

#define NUM_STATES 5

#define NUM_INPUTS 7

#define STACK_CAPACITY_EXTRA 1

#define PRIORITY_PARENTHESIS -1
#define PRIORITY_NULL_TERM -99
#define PRIORITY_ADDITION 0
#define PRIORITY_SUBTRACTION 1
#define PRIORITY_MULTIPLICATION 3
#define PRIORITY_DIVISION 3
#define PRIORITY_EXPONENTIATION 4

#define FLOAT_ZERO 0.0


typedef enum
{
	WAITING_NUMBER,
	WAITING_OPERATION,
	ACCEPT,
	TRAP,
	NOTHING
} calc_state_t;

typedef enum
{
	NUMBER,
	OPERATION,
	SPACE,
	OPEN_P,
	CLOSE_P,
	NULL_TERMINATOR,
	WRONG_INPUT
} calc_input_t;

typedef struct
{
    calc_input_t input_type;
    double num;
    char op;
} token_t;

typedef enum
{
	LEFT,
	RIGHT
	
} associativity_t;

typedef calc_status_t (*handler_t)(double num, char op);
typedef token_t (*f_token_t)(void);
typedef calc_status_t (*operation_func_t)(double left, double right, double* result);

typedef struct
{
	calc_state_t state;
	handler_t handler;
} entry_t;

typedef struct
{
	associativity_t associativity;
	int priority;
	char symbol;
	operation_func_t func;
} operation_t;

static operation_t g_operations_lut[ASCII_SIZE];

static stack_t* g_stack_op = NULL;
static stack_t* g_stack_nums = NULL;

f_token_t g_tokenizer[2][ASCII_SIZE];
static int g_char_to_input[ASCII_SIZE];

static void InitializeLUTs(void);
static token_t GetNextToken(calc_state_t state);
static void DestroyStacks(void);
static calc_status_t StackEvalOnce(void);
static calc_status_t Eval(char oper, double left, double right, double* result);

static calc_status_t HandlerDoNothing(double num, char op);
static calc_status_t HandlerCloseParenthesis(double num, char op);
static calc_status_t HandlerPushOpenParenthesis(double num, char op);
static calc_status_t HandlerPushNum(double num, char op);
static calc_status_t HandlerSyntaxError(double num, char op);
static calc_status_t HandlerEvaluateStack(double num, char op);
static calc_status_t HandlerPushOperator(double num, char op);

token_t open_parenthesis(void);
token_t number(void);
token_t close_parenthesis(void);
token_t operation(void);
token_t space_func(void);
token_t string_end(void);
token_t error_func(void);
token_t default_func(void);

static calc_status_t AddOperation(double left, double right, double* result);
static calc_status_t SubtractOperation(double left, double right, double* result);
static calc_status_t MultiplyOperation(double left, double right, double* result);
static calc_status_t DivideOperation(double left, double right, double* result);
static calc_status_t PowerOperation(double left, double right, double* result);
static calc_status_t InvalidOperation(double left, double right, double* result);



static entry_t g_transition_table[NUM_STATES][NUM_INPUTS] = 
{
	{
		{WAITING_OPERATION, 	HandlerPushNum},
		{WAITING_NUMBER,        HandlerPushNum},
		{WAITING_NUMBER,		HandlerDoNothing}, 
		{WAITING_NUMBER, 		HandlerPushOpenParenthesis},
		{TRAP, 					HandlerSyntaxError},
		{TRAP, 					HandlerSyntaxError},
		{TRAP, 					HandlerSyntaxError}
	},
	{
		{TRAP, 					HandlerSyntaxError},
		{WAITING_NUMBER, 		HandlerPushOperator},
		{WAITING_OPERATION, 	HandlerDoNothing},
		{TRAP, 					HandlerSyntaxError},
		{WAITING_OPERATION, 	HandlerCloseParenthesis},
		{ACCEPT, 				HandlerEvaluateStack},
		{TRAP, 					HandlerSyntaxError}
	},
	{{TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}},
	{{TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}},
	{{TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}, {TRAP, NULL}}
	
};

static const char* g_tmp = NULL;
static char* next = NULL;
calc_status_t Calculate(const char* exp, double* res)
{
	size_t i = 0;
	token_t token = {NUMBER, FLOAT_ZERO, '\0'};
	calc_status_t status = CALC_SUCCESS;
	entry_t curr_to_execute = {0};
	size_t capacity = 0;
	char dummy_oper = '\0';

	InitializeLUTs();
	assert(res);	
	assert(exp);
	capacity = strlen(exp);
	g_stack_op = StackCreate(capacity + STACK_CAPACITY_EXTRA, sizeof(char));
	g_stack_nums = StackCreate(capacity + STACK_CAPACITY_EXTRA, sizeof(double));
	StackPushElement(&dummy_oper ,g_stack_op);
	
	g_tmp = exp;
	curr_to_execute.state = WAITING_NUMBER;
    curr_to_execute.handler = NULL;
    *res = 0;
	i = 0;
	while (ACCEPT != curr_to_execute.state && TRAP != curr_to_execute.state)
	{
		++i;
		token = GetNextToken(curr_to_execute.state);
		
        curr_to_execute = g_transition_table[curr_to_execute.state][token.input_type];
		
        status = curr_to_execute.handler(token.num, token.op);
		
		
        if (CALC_SUCCESS != status)
        {
            DestroyStacks();
            return status;
        }
	}
	if (TRAP == curr_to_execute.state)
    {
        DestroyStacks();
        return CALC_SYNTAX_ERROR;
    }
    
    *res = *(double*)StackPeek(g_stack_nums);
    DestroyStacks();
    return CALC_SUCCESS;
}


/*************************** HANDLERS *************************************/
static calc_status_t HandlerDoNothing(double num, char op)
{
	(void)num;
    (void)op;
    return CALC_SUCCESS;
}

static calc_status_t HandlerCloseParenthesis(double num, char op)
{
    char oper = '\0';
    calc_status_t status = CALC_SUCCESS;
    
    (void)num;
    (void)op;
    
    if (StackIsEmpty(g_stack_op))
    {
        return CALC_SYNTAX_ERROR;
    }
    
    oper = *(char*)StackPeek(g_stack_op);
    
    while ('(' != oper)
    {
		if ('\0' == oper)
        {
            return CALC_SYNTAX_ERROR;
        }

        status = StackEvalOnce();
        if (CALC_SUCCESS != status)
        {
            return status;
        }
        
        if (StackIsEmpty(g_stack_op))
        {
            return CALC_SYNTAX_ERROR;
        }
        
        oper = *(char*)StackPeek(g_stack_op);
    }
    
    StackPopElement(g_stack_op);
    
    return CALC_SUCCESS;
}

static calc_status_t HandlerPushOpenParenthesis(double num, char op)
{
    (void)num;
	
    StackPushElement(&op, g_stack_op);
    return CALC_SUCCESS;
}

static calc_status_t HandlerPushNum(double num, char op)
{
	(void)op;
	
    StackPushElement(&num, g_stack_nums);
    return CALC_SUCCESS;
}

static calc_status_t HandlerSyntaxError(double num, char op)
{
    (void)num;
    (void)op;
	
    return CALC_SYNTAX_ERROR;
}

static calc_status_t HandlerEvaluateStack(double num, char op)
{
    calc_status_t status = CALC_SUCCESS;
    
    (void)num;
    (void)op;
    
    while (!StackIsEmpty(g_stack_op) && '\0' != *(char*)StackPeek(g_stack_op))
    {
        if ('(' == *(char*)StackPeek(g_stack_op))
        {
            return CALC_SYNTAX_ERROR;
        }
        
        status = StackEvalOnce();
        if (CALC_SUCCESS != status)
        {
            return status;
        }
    }
    
    return CALC_SUCCESS;
}

static calc_status_t HandlerPushOperator(double num, char op)
{
    calc_status_t status = CALC_SUCCESS;
    operation_t oper_s = {0};
    operation_t op_s = {0};
	
    (void)num;
    
	if(StackIsEmpty(g_stack_op))
	{
		StackPushElement(&op, g_stack_op);
		return CALC_SUCCESS;
	}
	
	op_s   = g_operations_lut[(unsigned char)op];
	oper_s = g_operations_lut[*(unsigned char*)StackPeek(g_stack_op)];
    
    while (oper_s.priority > op_s.priority || 
           (oper_s.priority == op_s.priority && oper_s.associativity == LEFT))
    {
        status = StackEvalOnce();
        if (CALC_SUCCESS != status)
        {
            return status;
        }
        
       	oper_s = g_operations_lut[*(unsigned char*)StackPeek(g_stack_op)];
    }
    
    StackPushElement(&op, g_stack_op);
    return CALC_SUCCESS;
}

/*************************** HELPER FINCTIONS *************************************/

static void InitializeLUTs(void)
{
    size_t i = 0;
	static int initialized = 0;
	
	if (initialized)
    {
        return;
    }

	for (i = 0; i < ASCII_SIZE; ++i)
    {
        g_char_to_input[i] = OPERATION;
    }
	
    g_char_to_input[' '] = SPACE;
    g_char_to_input['+'] = OPERATION;
    g_char_to_input['-'] = OPERATION;
    g_char_to_input['*'] = OPERATION;
    g_char_to_input['/'] = OPERATION;
    g_char_to_input['^'] = OPERATION;
    g_char_to_input['('] = OPEN_P;
    g_char_to_input[')'] = CLOSE_P;
    g_char_to_input['\0'] = NULL_TERMINATOR;
    
	for (i=0; i < ASCII_SIZE; ++i)
	{
		g_tokenizer[WAITING_NUMBER][i] = &error_func;
		g_tokenizer[WAITING_OPERATION][i] = &error_func;
	}

	g_tokenizer[WAITING_NUMBER]['('] = &open_parenthesis;
	g_tokenizer[WAITING_NUMBER]['0'] = &number;
	g_tokenizer[WAITING_NUMBER]['1'] = &number;
	g_tokenizer[WAITING_NUMBER]['2'] = &number;
	g_tokenizer[WAITING_NUMBER]['3'] = &number;
	g_tokenizer[WAITING_NUMBER]['4'] = &number;
	g_tokenizer[WAITING_NUMBER]['5'] = &number;
	g_tokenizer[WAITING_NUMBER]['6'] = &number;
	g_tokenizer[WAITING_NUMBER]['7'] = &number;
	g_tokenizer[WAITING_NUMBER]['8'] = &number;
	g_tokenizer[WAITING_NUMBER]['9'] = &number;
	g_tokenizer[WAITING_NUMBER]['+'] = &number;
	g_tokenizer[WAITING_NUMBER]['-'] = &number;
	g_tokenizer[WAITING_NUMBER]['\0'] = &string_end;	
	g_tokenizer[WAITING_NUMBER][' '] = &space_func;
	g_tokenizer[WAITING_NUMBER]['\n'] = &space_func;
	
	g_tokenizer[WAITING_OPERATION]['\n'] = &space_func;
	g_tokenizer[WAITING_OPERATION][')'] = &close_parenthesis;
	g_tokenizer[WAITING_OPERATION]['+'] = &operation;
	g_tokenizer[WAITING_OPERATION]['-'] = &operation;
	g_tokenizer[WAITING_OPERATION]['/'] = &operation;
	g_tokenizer[WAITING_OPERATION]['*'] = &operation;
	g_tokenizer[WAITING_OPERATION]['^'] = &operation;
	g_tokenizer[WAITING_OPERATION]['\0'] = &string_end;
	g_tokenizer[WAITING_OPERATION][' '] = &space_func;

	for (i = 0; i < ASCII_SIZE; ++i)
	{
		g_operations_lut[i].associativity = LEFT;
		g_operations_lut[i].priority = 0;
		g_operations_lut[i].symbol = 0;
		g_operations_lut[i].func = InvalidOperation;
	}
	
	g_operations_lut['+'].associativity = LEFT;
	g_operations_lut['+'].priority = PRIORITY_ADDITION;
	g_operations_lut['+'].symbol = '+';
	g_operations_lut['+'].func = AddOperation;
	
	g_operations_lut['-'].associativity = LEFT;
	g_operations_lut['-'].priority = PRIORITY_SUBTRACTION;
	g_operations_lut['-'].symbol = '-';
	g_operations_lut['-'].func = SubtractOperation;
	
	g_operations_lut['*'].associativity = LEFT;
	g_operations_lut['*'].priority = PRIORITY_MULTIPLICATION;
	g_operations_lut['*'].symbol = '*';
	g_operations_lut['*'].func = MultiplyOperation;
	
	g_operations_lut['/'].associativity = LEFT;
	g_operations_lut['/'].priority = PRIORITY_DIVISION;
	g_operations_lut['/'].symbol = '/';
	g_operations_lut['/'].func = DivideOperation;
	
	g_operations_lut['^'].associativity = RIGHT;
	g_operations_lut['^'].priority = PRIORITY_EXPONENTIATION;
	g_operations_lut['^'].symbol = '^';
	g_operations_lut['^'].func = PowerOperation;
	
	g_operations_lut['('].associativity = LEFT;
	g_operations_lut['('].priority = PRIORITY_PARENTHESIS;
	g_operations_lut['('].symbol = '(';
	g_operations_lut['('].func = InvalidOperation;
	
	g_operations_lut[')'].associativity = LEFT;
	g_operations_lut[')'].priority = PRIORITY_PARENTHESIS;
	g_operations_lut[')'].symbol = ')';
	g_operations_lut[')'].func = InvalidOperation;
	
	g_operations_lut['\0'].associativity = LEFT;
	g_operations_lut['\0'].priority = PRIORITY_NULL_TERM;
	g_operations_lut['\0'].symbol = '\0';
	g_operations_lut['\0'].func = InvalidOperation;
}



static token_t GetNextToken(calc_state_t state)
{
	return g_tokenizer[state][(unsigned char)*g_tmp]();
}

static void DestroyStacks()
{
	assert(g_stack_nums);
	assert(g_stack_op);
	
	StackDestroy(g_stack_nums);
	StackDestroy(g_stack_op);
	
	g_stack_nums = NULL;
	g_stack_op = NULL;
}

static calc_status_t StackEvalOnce()
{
	double right = 0;
	double left = 0;
	operation_t oper_s;
	double result = 0;
	calc_status_t status = CALC_SUCCESS;
	
	right = *(double*)StackPeek(g_stack_nums);
	StackPopElement(g_stack_nums);
	
	left = *(double*)StackPeek(g_stack_nums);
	StackPopElement(g_stack_nums);
	
	oper_s = g_operations_lut[*(unsigned char*)StackPeek(g_stack_op)];
	StackPopElement(g_stack_op);
	status = Eval(oper_s.symbol, left, right, &result);
    if (CALC_SUCCESS != status)
    {
        return status;
    }
    
    StackPushElement(&result, g_stack_nums);
    return CALC_SUCCESS;
	
}

static calc_status_t Eval(char oper, double left, double right, double* result)
{
    assert(result);
	return g_operations_lut[(unsigned char)oper].func(left, right, result);
}

token_t open_parenthesis(void)
{
	token_t token = {OPEN_P, FLOAT_ZERO, '('};

	++g_tmp;
	
	return token;
}

token_t number(void)
{	
	char* start = NULL;
	token_t token = {NUMBER, FLOAT_ZERO, '\0'};
	
	start = (char*)g_tmp;
	errno = 0;
	token.num = strtod(g_tmp, &next);
	
	if (next == start)
	{
		token.input_type = WRONG_INPUT;
		token.num = FLOAT_ZERO;
	}
	else if (ERANGE == errno)
	{
		token.input_type = WRONG_INPUT;
		token.num = FLOAT_ZERO;
	}
	
	g_tmp = next;
	next = NULL;
	return token;
}


token_t close_parenthesis(void)
{
	token_t token = {CLOSE_P, FLOAT_ZERO, ')'};

	++g_tmp;
	
	return token;
}

token_t operation(void)
{
	token_t token = {OPERATION, FLOAT_ZERO, '\0'};
	
	token.op = *g_tmp;
	++g_tmp;
	
	return token;
}

token_t space_func(void)
{
	token_t token = {SPACE, FLOAT_ZERO, '\0'};
	
	++g_tmp;
	
	return token;
}

token_t string_end(void)
{
	token_t token = {NULL_TERMINATOR, FLOAT_ZERO, '\0'};
	
	return token;
}

token_t error_func(void)
{
	token_t token = {WRONG_INPUT, FLOAT_ZERO, '\0'};
	
	return token;
}

/* Operation functions */
static calc_status_t AddOperation(double left, double right, double* result)
{
	assert(result);
	*result = left + right;
	return CALC_SUCCESS;
}

static calc_status_t SubtractOperation(double left, double right, double* result)
{
	assert(result);
	*result = left - right;
	return CALC_SUCCESS;
}

static calc_status_t MultiplyOperation(double left, double right, double* result)
{
	assert(result);
	*result = left * right;
	return CALC_SUCCESS;
}

static calc_status_t DivideOperation(double left, double right, double* result)
{
	assert(result);
	
	if (FLOAT_ZERO == right)
	{
		return CALC_MATH_ERROR;
	}
	
	*result = left / right;
	return CALC_SUCCESS;
}

static calc_status_t PowerOperation(double left, double right, double* result)
{
	assert(result);
	*result = pow(left, right);
	return CALC_SUCCESS;
}

static calc_status_t InvalidOperation(double left, double right, double* result)
{
	assert(result);
	(void)left;
	(void)right;
	return CALC_SYNTAX_ERROR;
}
