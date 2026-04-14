/******************************************************************************
File: Knight.c
Name: Adir Ozeri
Date: 10-12-2025
Reviewer: Oshri
******************************************************************************/

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include <time.h>

#include "Knight.h"
#include "BitArray.h"

#define SUCCESS 0
#define FAILURE 1
#define BIAS 0x44
#define INVALID_POS 0xFF
#define TRUE 1
#define FALSE 0
#define BOARD_CHECK_MASK 0x88
#define VALID_POS_MASK 0x77  
#define XMASK 0x07
#define YMASK 0x70


static const pos_xy_t g_knight_moves[MAX_MOVES] = {
    0x52,  /*  1 - 2 * BOARD_DIM;  0x1-2 */
    0x63,  /*  2 - BOARD_DIM;      0x2-1 */
    0x65,  /*  2 + BOARD_DIM;      0x21 */
    0x56,  /*  1 + 2 * BOARD_DIM;  0x12 */
    0x36,  /* -1 + 2 * BOARD_DIM;  0x-12 */
    0x25,  /* -2 + BOARD_DIM;      0x-21 */
    0x23,  /* -2 - BOARD_DIM;      0x-2-1 */
    0x32   /* -1 - 2 * BOARD_DIM;  0x-1-2 */
};

static knight_status_t KnightSolveBacktrackingHelper(pos_xy_t pos, bit_array_t board, path_t res_path, size_t depth, clock_t start_time);
static knight_status_t KnightSolveHeuristicHelper(pos_xy_t pos, bit_array_t board, path_t res_path, size_t depth, clock_t start_time);
static size_t PosToIndex(pos_xy_t pos);
static pos_xy_t MakeMove(pos_xy_t pos, size_t move_idx);
static int CountAvailableMoves(pos_xy_t pos, bit_array_t board);
static pos_xy_t FindBestMove(pos_xy_t pos, bit_array_t board);

knight_status_t KnightSolveBacktracking(pos_xy_t pos, path_t res_path)
{
    bit_array_t board = 0;
    clock_t start_time = clock();

    board = BitArraySetBit(board, PosToIndex(pos));

    return KnightSolveBacktrackingHelper(pos, board, res_path, 0, start_time);
}

static knight_status_t KnightSolveBacktrackingHelper(pos_xy_t pos, bit_array_t board, path_t res_path, size_t depth, clock_t start_time)
{
    size_t i = 0;
    pos_xy_t next_pos = 0;
    size_t next_idx = 0;
    clock_t current_time = 0;
    double elapsed_time = 0;
    
    current_time = clock();
    elapsed_time = (double)(current_time - start_time) / CLOCKS_PER_SEC;
    
    if (elapsed_time > 300)
    {
        return KNIGHT_TIMEOUT;
    }
    
    if (BitArrayCountSetBits(board) == BOARD_SIZE)
    {
        res_path[depth] = pos;
        return KNIGHT_SUCCESS;
    }
    
    for (i = 0; i < MAX_MOVES; ++i)
    {
        next_pos = MakeMove(pos, i);
        if (INVALID_POS == next_pos)
        {
            continue;
        }
        
        next_idx = PosToIndex(next_pos);
        if (BitArrayGetValue(board, next_idx))
        {
            continue;
        }
        
        board = BitArraySetBit(board, next_idx);
    
        if (KNIGHT_SUCCESS == KnightSolveBacktrackingHelper(next_pos, board, res_path, depth + 1, start_time))
        {
            res_path[depth] = pos;
            return KNIGHT_SUCCESS;
        }
        
        board = BitArrayResetBit(board, next_idx);
    }
    
    return KNIGHT_FAILED_TO_FIND;
}
knight_status_t KnightSolveHeuristic(pos_xy_t pos, path_t res_path)
{
    bit_array_t board = 0;
    knight_status_t result = KNIGHT_FAILED_TO_FIND;
    clock_t start_time = clock();
    
    board = BitArraySetBit(board, PosToIndex(pos));
    result = KnightSolveHeuristicHelper(pos, board, res_path, 0, start_time);
    
    return result;
}


static knight_status_t KnightSolveHeuristicHelper(pos_xy_t pos, bit_array_t board, path_t res_path, size_t depth, clock_t start_time)
{
    pos_xy_t best_move = INVALID_POS;
    size_t next_idx = 0;
    clock_t current_time = 0;
    double elapsed_time = 0;
    
    current_time = clock();
    elapsed_time = (double)(current_time - start_time) / CLOCKS_PER_SEC;
    
    if (elapsed_time > 300)
    {
        return KNIGHT_TIMEOUT;
    }
    
    if (BitArrayCountSetBits(board) == BOARD_SIZE)
    {
        res_path[depth] = pos;
        return KNIGHT_SUCCESS;
    }
    
    best_move = FindBestMove(pos, board);
    
    if (INVALID_POS == best_move)
    {
        return KNIGHT_FAILED_TO_FIND;
    }
    
    next_idx = PosToIndex(best_move);
    board = BitArraySetBit(board, next_idx);
    
    if (KNIGHT_SUCCESS == KnightSolveHeuristicHelper(best_move, board, res_path, depth + 1, start_time))
    {
        res_path[depth] = pos;
        return KNIGHT_SUCCESS;
    }
    
    return KNIGHT_FAILED_TO_FIND;
}

static pos_xy_t FindBestMove(pos_xy_t pos, bit_array_t board)
{
    size_t i = 0;
    pos_xy_t next_pos = 0;
    size_t next_idx = 0;
    pos_xy_t best_move = INVALID_POS;
    int min_count = MAX_MOVES + 1;
    int current_count = 0;
    
    for (i = 0; i < MAX_MOVES; ++i)
    {
        next_pos = MakeMove(pos, i);
        if (INVALID_POS == next_pos)
        {
            continue;
        }
        
        next_idx = PosToIndex(next_pos);
        if (BitArrayGetValue(board, next_idx))
        {
            continue;
        }
        
        current_count = CountAvailableMoves(next_pos, board);
        
        if (current_count < min_count)
        {
            min_count = current_count;
            best_move = next_pos;
        }
    }
    
    return best_move;
}

static int CountAvailableMoves(pos_xy_t pos, bit_array_t board)
{
    size_t i = 0;
    int count = 0;
    pos_xy_t next_pos = 0;
    size_t next_idx = 0;
    
    for (i = 0; i < MAX_MOVES; ++i)
    {
        next_pos = MakeMove(pos, i);
        if (INVALID_POS == next_pos)
        {
            continue;
        }
        
        next_idx = PosToIndex(next_pos);
        if (!BitArrayGetValue(board, next_idx))
        {
            ++count;
        }
    }
    
    return count;
}


static pos_xy_t MakeMove(pos_xy_t pos, size_t move_idx)
{
    pos_xy_t new_pos = 0;
    
    assert(move_idx < MAX_MOVES);
    
    new_pos = (pos + g_knight_moves[move_idx] - BIAS);
    
    if (new_pos & BOARD_CHECK_MASK)
    {
        return INVALID_POS;
    }
    
    return new_pos & VALID_POS_MASK;
}

static size_t PosToIndex(pos_xy_t pos)
{
    return ((pos >> 4) & XMASK) * 8 + (pos & XMASK);
}
