#include <stdio.h>
#include <unistd.h>

#define GRID_COLS 20
#define GRID_ROWS 20
#define CELLS (GRID_COLS*GRID_ROWS)
#define ALIVE '*'
#define DEAD '.'
// this function sets the specified cell at x,y at the specified state 

/*translate the specifeid x, y grid point into the index in the linear 
array, this fubction implements wrapping , so both neagative and poditive 
coordinates that are out of the grid will wrap around*/
int celltooffset(int x, int y){
    if(x < 0)  {
        x = (-x) % GRID_COLS;
        x = GRID_COLS + x;
    }
    if ( y <0){
        y = (-y) % GRID_ROWS;
        y = GRID_ROWS + y;
    }

    if( x >= GRID_COLS) x = x % GRID_COLS;
    if (y >= GRID_ROWS) y = y % GRID_ROWS; 
    return y*GRID_COLS+x;
}

void setcell(char *grid,int x, int y,int state){
        grid[celltooffset(x,y)] = state;
}

//returns teh state of the grid at x,y
char getcell( char *grid,  int x, int y){
    return grid[celltooffset(x,y)];

}
// shows the grid 
void printgrid(char *grid){
    printf("\x1b[H\x1b[2J\x1b[3J");
    for( int y=0; y < GRID_ROWS; y++){
        for (int x = 0; x < GRID_COLS; x++){
        printf("%c", getcell(grid,x,y));
        }
        printf("\n");
    }
}

void setgrid(char *grid, char state){
   for( int y=0; y < GRID_ROWS; y++){
        for (int x = 0; x < GRID_COLS; x++){
        setcell(grid,x,y,state);
        }
        
}
}
// number of living cells neighbors of x,y
int count_living_neighbors(char *grid, int x , int y){
    int  alive = 0;
    for (int yo =-1; yo <=1; yo ++){
        for( int xo = -1; xo <=1; xo++){
            if ( xo == 0 && yo == 0) continue;
            if (getcell(grid,x+xo,y+yo == ALIVE)) alive++;

        }
    }return alive;
}


//compute the new state 
void newstate(char *old, char *new){
    for( int y=0; y < GRID_ROWS; y++){
        for (int x = 0; x < GRID_COLS; x++){
            int n_alive = count_living_neighbors(old,x,y);
            int new_state = DEAD;
            if (getcell(old,x,y) == ALIVE){
                if(n_alive == 2 || n_alive == 3 ){
                    new_state = ALIVE;
                }else{
                    new_state = DEAD;}
            }else{
                if( n_alive == 3 ){
                    new_state = ALIVE;}
                }
                setcell(new,x,y,new_state);
            
    }

}}

int main(void) {
    char old_grid [CELLS];
    char new_grid [CELLS];
    setgrid(old_grid,DEAD);
    setcell(old_grid,10,10,ALIVE);
    
    
    setcell(old_grid,9,10,ALIVE);
    setcell(old_grid,11,10,ALIVE);
    setcell(old_grid,11,9,ALIVE);
    setcell(old_grid,10,8,ALIVE);
    while(1){
        newstate(old_grid, new_grid);
        printgrid(new_grid);
        sleep(1);
        newstate(new_grid, old_grid);
        printgrid(old_grid);
        sleep(1);
    }
    return 0;

    }