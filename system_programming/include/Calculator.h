#ifndef __CALCULATOR_H__
#define __CALCULATOR_H__
/* 
typedef enum
{
	SUCCESS,
	SYNTAX_FAIL,
	MATH_FAIL,
	OPERATION_NOT_IN_DICT
} calc_status_t;
 */

typedef enum CalcStatus
{
	CALC_SUCCESS,
	CALC_MATH_ERROR,
	CALC_SYNTAX_ERROR,
	CALC_ALLOC_FAILURE
}
calc_status_t;


/**
 * Name: Calculator
 * 
 * Description:
 *   Validate and calculate a mathematical expressions
 * 
 * Params:
 *      @param exp - a valid string representation of mathematical expression
 *      @param res - out param value of evaluated expression
 *  
 *  Space Complexity: O(n)
 *  Time Complexity: O(?) 
 *
 * Returns:
 *  enum of evaluation status
 */
calc_status_t Calculate(const char* exp, double* res);

#endif /*__CALCULATOR_H__*/