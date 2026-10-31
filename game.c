#include <stdio.h>

#define GRID_COLS 25;
#define GRID_ROWS 25;
#define ALIVE '*';
#define DEAD '.';
// this function sets the specified cell at x,y at the specified state 

/*translate the specifeid x, y grid point into the index in the linear 
array, this fubction implements wrapping , so both neagative and poditive 
coordinates that are out of the grid will wrap around*/
int celltooffset(int x, int y){
    if( x >= GRID_COLS) x = x % GRID_COLS;
    
}

void setcell(char *grid,int x, int y,int state){
        grid[y*GRID_COLS + x] = state;
}

//returns teh state of the grid at x,y
char getcell( char *grid,  int x, int y){
    return grid[y*GRID_COLS+x];

}



int main(void) {
    char grid[GRID_COLS*GRID_ROWS];
    setcell(grid,10,10,ALIVE); }