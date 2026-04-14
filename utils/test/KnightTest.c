#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "Knight.h"
#include "BitArray.h"


#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))

#define INVALID_POS 0x88

static size_t PosToIndex(pos_xy_t pos);
static void PrintBoardGrid(int board_grid[BOARD_SIZE]);
static void PlaybackSolution(size_t board_indices[BOARD_SIZE]);
static void PathToIndices(path_t path, size_t board_indices[BOARD_SIZE]);
static void PrintPath(size_t board_indices[]);
static void TestKnightBacktracking();
static void TestKnightSolveHeuristic();
static pos_xy_t XYToPos(int x, int y);



int main(void)
{
    int choice = 0;
    
    printf("Knight's Tour Solver\n");
    printf("1. Heuristic (Warnsdorff's rule)\n");
    printf("2. Backtracking\n");
    printf("Enter your choice (1 or 2): ");
    scanf("%d", &choice);
    
    if (1 == choice)
    {
        TestKnightSolveHeuristic();
    }
    else if (2 == choice)
    {
        TestKnightBacktracking();
    }
    else
    {
        printf("Invalid choice\n");
    }
    
    return 0;
}

static void TestKnightSolveHeuristic(void)
{
    int status = 0;
    clock_t start_t = 0;
    clock_t end_t = 0;
    double total_t = 0;
    int minutes = 0;
    int seconds = 0;
    size_t i = 0;
    int x = 0;
    int y = 0;
    pos_xy_t pos = 0;
    path_t path;
    size_t board_indices[BOARD_SIZE];
    
    printf("Enter starting X coordinate (0-7): ");
    scanf("%d", &x);
    printf("Enter starting Y coordinate (0-7): ");
    scanf("%d", &y);
    
    pos = XYToPos(x, y);
    
    for (i = 0; i < BOARD_SIZE; ++i)
    {
        path[i] = 0;
        board_indices[i] = 0;
    }
    
    start_t = clock();
    status = KnightSolveHeuristic(pos, path);
    end_t = clock();
    
    total_t = (double)(end_t - start_t) / CLOCKS_PER_SEC;
    minutes = (int)(total_t / 60);
    seconds = (int)total_t % 60;
    
    printf("\nTotal time taken by CPU: %02d:%02d\n", minutes, seconds);
    printf("Starting position 0x%02x, status is %d\n", pos, status);
    
    if (KNIGHT_SUCCESS == status)
    {
        PathToIndices(path, board_indices);
        
        printf("Printing Path:\n");
        for (i = 0; i < BOARD_SIZE; ++i)
        {
            printf("%lu ", (unsigned long)board_indices[i]);
        }
        printf("\n");
        
        PrintPath(board_indices);
        PlaybackSolution(board_indices);
    }
    else
    {
        printf("Failed to find solution\n");
    }
}

static void TestKnightBacktracking(void)
{
    int status = 0;
    clock_t start_t = 0;
    clock_t end_t = 0;
    double total_t = 0;
    int minutes = 0;
    int seconds = 0;
    size_t i = 0;
    int x = 0;
    int y = 0;
    pos_xy_t pos = 0;
    path_t path = {0};
    size_t board_indices[BOARD_SIZE] = {0};
    
    printf("Enter starting X coordinate (0-7): ");
    scanf("%d", &x);
    printf("Enter starting Y coordinate (0-7): ");
    scanf("%d", &y);
    
    pos = XYToPos(x, y);
    
    start_t = clock();
    status = KnightSolveBacktracking(pos, path);
    end_t = clock();
    
    total_t = (double)(end_t - start_t) / CLOCKS_PER_SEC;
    minutes = (int)(total_t / 60);
    seconds = (int)total_t % 60;
    
    PathToIndices(path, board_indices);

    if (KNIGHT_SUCCESS == status)
    {
        PrintPath(board_indices);
        PlaybackSolution(board_indices);
    }
    
    printf("\nTotal time taken by CPU: %02d:%02d\n", minutes, seconds);
    printf("Starting position 0x%02x, status is %d\n", pos, status);

    printf("Printing Path:\n");
    
    for (i = 0; i < BOARD_SIZE; ++i)
    {
        printf("%lu ", (unsigned long)board_indices[i]);
    }
    printf("\n");
}

static pos_xy_t XYToPos(int x, int y)
{
    pos_xy_t pos = 0;
    
    if (x < 0 || x >= BOARD_DIM || y < 0 || y >= BOARD_DIM)
    {
        return INVALID_POS;
    }
    
    pos = (pos_xy_t)((y << 4) | x);
    
    return pos;
}

static void PrintPath(size_t board_indices[])
{
    size_t i = 0;
    for (i = 0; i < BOARD_SIZE; ++i)
    {
        printf("step[%lu] = index %lu\n", i, board_indices[i]);
    }
}

static size_t PosToIndex(pos_xy_t pos)
{
    return ((pos >> 4) & 0x07) * 8 + (pos & 0x07);
}



static void PrintBoardGrid(int board_grid[BOARD_SIZE])
{
    size_t i = 0;
    size_t j = 0;
    size_t current_idx = 0;

    for (i = 0; i < 8; ++i)
    {
        for (j = 0; j < 8; ++j)
        {
            current_idx = i * 8 + j;
            
            if (board_grid[current_idx] >= 0)
            {
                printf("%2d ", board_grid[current_idx]);
            }
            else
            {
                printf(" . ");
            }
        }
        printf("\n");
    }
    printf("\n");
}


static void PlaybackSolution(size_t board_indices[BOARD_SIZE])
{
    size_t i = 0;
    int board_grid[BOARD_SIZE];
    
    for (i = 0; i < BOARD_SIZE; ++i)
    {
        board_grid[i] = -1;
    }
    
    for (i = 0; i < BOARD_SIZE; ++i)
    {
        board_grid[board_indices[i]] = i;
        
        system("clear");
        
        PrintBoardGrid(board_grid);
        
        usleep(50000);
    }
    
}

static void PathToIndices(path_t path, size_t board_indices[BOARD_SIZE])
{
    size_t j = 0;
    
    for (j = 0; j < BOARD_SIZE; ++j)
    {
        board_indices[j] = PosToIndex(path[j]);
    }
}