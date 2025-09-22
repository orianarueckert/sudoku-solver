/* 
*  Sodoku_Solver solves an unsovled sudoku puzzle that is hardcoded in main(). 
*  Contains 4 functions, main, print, isValid and solveSudoku
*  Written by: Oriana Rueckert
*  Date: March 1, 2024
*/

#include <stdio.h>

#define N 9 // number of rows/columns 
int count = 0; // initializes global variable that will count the number of times solveSudoku() is called

void print(int grid[N][N]);
int isValid(int grid[N][N], int row, int col, int num);
int solveSudoku(int grid[N][N], int row, int col);

/*
* Function: main
*   Declares the input grid that is an unsolved sudoku puzzle and calls print() and solveSudoku() to solve the hard coded sudoku puzzle
*   returns: 0 if nothing else has been returned yet.
*/

int main(){
    
   int grid[N][N] = {{0, 2, 0, 0, 0, 0, 0, 0, 0},
                    {0, 0, 0, 6, 0, 0, 0, 0, 3},
                    {0, 7, 4, 0, 8, 0, 0, 0, 0},
                    {0, 0, 0, 0, 0, 3, 0, 0, 2},
                    {0, 8, 0, 0, 4, 0, 0, 1, 0},
                    {6, 0, 0, 5, 0, 0, 0, 0, 0},
                    {0, 0, 0, 0, 1, 0, 7, 8, 0},
                    {5, 0, 0, 0, 0, 9, 0, 0, 0},
                    {0, 0, 0, 0, 0, 0, 0, 4, 0}}; 
    

   /* int grid[N][N]={{0, 0, 0, 0, 6, 0, 7, 9, 1},
                    {6, 8, 0, 0, 7, 0, 0, 8, 0},
                    {1, 9, 0, 0, 0, 4, 5, 0, 0},
                    {8, 2, 0, 1, 0, 0, 0, 4, 0},
                    {0, 0, 4, 6, 0, 2, 9, 0, 0},
                    {0, 5, 0, 0, 0, 3, 0, 2, 8},
                    {0, 0, 9, 3, 0, 0, 0, 7, 4},
                    {0, 4, 0, 0, 5, 0, 0, 3, 6},
                    {7, 0, 3, 0, 1, 8, 0, 0, 0}}; 
    */
    
    printf("The input Sudoku puzzle :\n");
    print(grid);

    if (solveSudoku(grid, 0, 0) == 1){
        printf("Solution found after %d iterations :\n", count);
        print(grid);
    }
    else{
        printf("No solution exists."); 
    }
    
    return 0;
    
}

/*
* Function: print 
*   Displays the current sudoku puzzle to the user. 
*   grid: a N x N array of type integer between 0-9
*   returns: nothing, but prints grid in a way that will make sense to the user
*/
void print(int grid[N][N]){
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++){
            printf("%d ", grid[i][j]);
            if((j + 1) % 3 == 0 ){
                printf("| ");
            }
        }
        if((i + 1) % 3 == 0){
                printf("\n-----------------------");
        }
        printf("\n");
    }
}

/*
* Function: isValid
*   Checks if a specified number is a valid entry in the sudoku puzzle
* 
*   grid: a N x N array of type integer between 0-9
*   row: integer specifiying a row in the sudoku puzzle
*   col: integer specifiying a column in the sudoku puzzle
*   num: integer that is being checked if it is a valid entry in the specified row and column
*   
*   returns: 1 if num is a valid entry in grid at the specified row and column or 0 if num is not a valid entry at the specified row and column
*/
int isValid(int grid[N][N], int row, int col, int num){
    
    // checks for if num is in specified row
    for(int i = 0; i < N; i++){
        if(grid[row][i] == num){
            return 0;
        }
    }

    // check for if num is in a specified column
    for(int i = 0; i < N; i++){
        if(grid[i][col] == num){
            return 0;
        }
    }

    // check if num is in box
    int beginOfBoxRow = row - row % 3;
    int beginOfBoxCol = col - col % 3;

    for(int x = 0; x < 3; x++){
        for(int y = 0; y < 3; y++){
            if(grid[x + beginOfBoxRow][y + beginOfBoxCol] == num){
                return 0;
            }
        }
    }

    return 1; // if we have gone through all of the above code without returning false, the entry must be valid 
}

/*
* Function: solveSudoku
*   Finds solution for sudoku puzzle by iterating through the puzzle starting at given row and colun
*
*   grid: a N x N array of type integer between 0-9
*   row: an integer specifying the rows of the sudoku puzzle
*   col: an integer specifying the columns of the sudoku puzzle
*
*   returns: 1 if the puzzle is solved, 0 if the puzzle is not solved
*/

int solveSudoku(int grid[N][N], int row, int col){
    count++;

    // if row is at 8 (which is the last row) and col is at 9, which does not exist, then the puzzle has been solved
    if((row == N - 1) && (col == N)){
        return 1; 
    }

    // once col has reached the end of the row in grid, go to the next row of grid and go back to the first column of grid which is when col = 0. 
    if(col == N){
        row++;
        col = 0;
    }

    // if the current position already contains a valid entry, move to the next entry
    if(grid[row][col] > 0){
        return solveSudoku(grid, row, col + 1);
    }

    
    for(int num = 1; num <= N; num++){
        if(isValid(grid, row, col, num) == 1){
            grid[row][col] = num; // assigning num to row, col after checking if num is in a valid position
            
            if(solveSudoku(grid, row, col + 1) == 1){ 
                return 1; // this checks if the puzzled is solved immediately after num has been assigned which I included to optimize my code.
            }
        }
        grid[row][col] = 0; // set the entry at row, col back to 0 since the entry was incorrect
    }

    return 0;

}