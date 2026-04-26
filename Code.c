// Game_of_Life-
// An epidemic simulation project using Conway's game of life concept
#include <stdio.h>
#include <unistd.h>
#include <conio.h>
#include <time.h>
#include <stdlib.h>

#define ROWS 38
#define COLS 60

//Global grids 
int grid[ROWS][COLS]={0};
int grid_buffer[ROWS][COLS]={0};

// Grid reset function (clears the grid to all 0s)
void clear_grid(int grid[ROWS][COLS]){
                    for(int r=0; r<ROWS; r++)
                    for(int c=0; c<COLS; c++)
                    grid[r][c] = 0;
}

// GROUND RULES FUNCTION
void rule_of_life(int grid[ROWS][COLS], int grid_buffer[ROWS][COLS]){
    while (1){
        
        printf("\033[H"); 
        for (int r = 0; r < ROWS; r++){
            for (int c = 0; c < COLS; c++){
                grid_buffer[r][c] = 0; 
                if (grid[r][c] == 1){
                    printf("\033[42m  \033[0m"); // Sets background to GREEN for live cell
                    }
                else{
                        printf("  "); // Regular black background
                }
            }
            printf("\n");
        }
        for (int r =0; r<ROWS; r++){
            for (int c=0;c <COLS;c++){
                int neighbours =0;

                for (int i = r - 1; i <= r + 1; i++){
                    for (int j = c - 1; j <= c + 1; j++){
                        
                        if (i >= 0 && i < ROWS && j >= 0 && j < COLS) {
                            
                            if (!(i == r && j == c)){
                                if (grid[i][j] == 1) neighbours++;
                            }
                        }
                    }
                }

                if (grid[r][c] == 1){
                    if (neighbours == 2 || neighbours == 3) grid_buffer[r][c] = 1;
                } else {
                    if (neighbours == 3) grid_buffer[r][c] = 1;
                }
            }
        }

        for (int r = 0; r < ROWS; r++){
            for (int c = 0; c < COLS; c++){
                grid[r][c] = grid_buffer[r][c];
            }
        }
        if (kbhit()) {
            char ch = getch();
            if (ch == 'q'){
                clear_grid(grid);
                break; // Exit the while loop to return to main menu
            }
        }

        usleep(200000);
    }
}

//2 period oscillator (can be used as a clock signal in more complex patterns, or just as a simple oscillating pattern)
void Blinker(int grid[ROWS][COLS], int startR, int startC) {
    // horizontal phase: 3 cells in a row
    grid[startR][startC-1] = 1;
    grid[startR][startC]   = 1;
    grid[startR][startC+1] = 1;
}

//3 GLIDER FUNCTION (standard pattern that moves diagonally across the grid)
void Glider(int grid[ROWS][COLS], int startR, int startC){
    grid[startR][startC] = 1;
    grid[startR+1][startC+1] = 1;
    grid[startR+2][startC+1] = 1;
    grid[startR+2][startC] = 1;
    grid[startR+2][startC-1] = 1;
}

//4 PULSAR FUNCTION (3 period oscillator pattern. Made of 48 cells in a specific symmetric pattern)
void Pulsar(int grid[ROWS][COLS], int startR, int startC){

    int offsets[] = {-6, -1};

    for (int i = 0; i < 2; i++){
        int d = offsets[i];

        if(d==-6){
        for (int j = -4; j <= -2; j++){

            grid[startR + d][startC + j]     = 1;   
            grid[startR + d][startC + j + 6] = 1;   
            grid[startR - d][startC + j]     = 1;
            grid[startR - d][startC + j + 6] = 1;
        }

        //Vertical arms
        for (int j = -4; j <= -2; j++){
            
            grid[startR + j][startC + d] = 1;
            grid[startR + j][startC -d] = 1;
            grid[startR - j][startC - d] = 1;
            grid[startR - j][startC + d] = 1;
            
        }
    }
        else if(d==-1){
            //horizontals
            for (int j = -4; j <= -2; j++){
                grid[startR+d][startC+j] = 1;
                grid[startR+d][startC-j] = 1;
                grid[startR-d][startC+j] = 1;
                grid[startR-d][startC-j] = 1;
            }
            //verticals
            for (int j = -4; j <= -2; j++){
                grid[startR+j][startC+d] = 1;
                grid[startR-j][startC+d] = 1;
                grid[startR+j][startC-d] = 1;
                grid[startR-j][startC-d] = 1;
            }
        }
    }

}

///5 Stochastic Simulations
///SIR Lite, Epidemic simulator
// Epidemic states
#define HEALTHY   0
#define INFECTED  1
#define RECOVERED 2
#define EMPTY     3
#define DEAD      4
void epidemic() {
    srand(time(NULL));
    float infect_rate;
    int recover_ticks;
    float death_rate;

    printf("Infection chance per sick neighbour (0.0-1.0): ");
    scanf("%f", &infect_rate);
    printf("Death rate for infected cells (0.0-1.0): ");
    scanf("%f", &death_rate);
    printf("Ticks to recover: ");
    scanf("%d", &recover_ticks);

    int infected_timer[ROWS][COLS]; 
    for(int r=0; r<ROWS; r++)
        for(int c=0; c<COLS; c++)
            infected_timer[r][c] = 0;

    // Initialize population
    for(int r=0; r<ROWS; r++)
        for(int c=0; c<COLS; c++)
            grid[r][c] = ((float)rand()/RAND_MAX < 0.5f) ? HEALTHY : EMPTY; 
    
    int population = 0;
    for(int r=0; r<ROWS; r++)
        for(int c=0; c<COLS; c++)
            if(grid[r][c] == HEALTHY) population++;   
    
    // Initial infection cluster
    int cr = ROWS/2, cc = COLS/2;
    for(int r = cr-1; r <= cr+1; r++) {
        for(int c = cc-1; c <= cc+1; c++) {
            if(r >= 0 && r < ROWS && c >= 0 && c < COLS) {
                grid[r][c] = INFECTED;
                infected_timer[r][c] = 1;
            }
        }
    }

    printf("\033[2J"); // Clear screen
    while(1) {
        printf("\033[H"); 
        int total_infected = 0;
        int total_dead = 0;

        // Draw the grid
        for(int r=0; r<ROWS; r++) {
            for(int c=0; c<COLS; c++) {
                if(grid[r][c] == INFECTED) {
                    printf("\033[41m  \033[0m"); // Red
                    total_infected++;
                } else if(grid[r][c] == HEALTHY) {
                    printf("\033[42m  \033[0m"); // Green
                } else if(grid[r][c] == RECOVERED) {
                    printf("\033[107m  \033[0m"); // White
                } else if(grid[r][c] == DEAD) {
                    printf("\033[100m  \033[0m"); // Grey
                    total_dead++;
                } else {
                    printf("  "); // Empty
                }
            }
            printf("\n");
        }

        printf("Population: %d | Infected: %d | Deaths: %d\n", population, total_infected, total_dead);
        fflush(stdout);

        if(total_infected == 0) break;

        for(int r=0; r<ROWS; r++)
            for(int c=0; c<COLS; c++)
                grid_buffer[r][c] = grid[r][c];

        for(int r=0; r<ROWS; r++) {
            for(int c=0; c<COLS; c++) {
                if(grid[r][c] == HEALTHY) {
                    int got_infected = 0;
                    for(int i = r-1; i <= r+1 && !got_infected; i++) {
                        for(int j = c-1; j <= c+1 && !got_infected; j++) {
                            if(i >= 0 && i < ROWS && j >= 0 && j < COLS && !(i==r && j==c)) {
                                if(grid[i][j] == INFECTED) {
                                    if((float)rand()/RAND_MAX < infect_rate) {
                                        grid_buffer[r][c] = INFECTED;
                                        infected_timer[r][c] = 1;
                                        got_infected = 1;
                                    }
                                }
                            }
                        }
                    }
                } else if(grid[r][c] == INFECTED) {
                    if((float)rand()/RAND_MAX < death_rate) {
                        grid_buffer[r][c] = DEAD;
                    } else {
                        infected_timer[r][c]++;
                        if(infected_timer[r][c] > recover_ticks) {
                            grid_buffer[r][c] = RECOVERED;
                            infected_timer[r][c] = 0;
                        }
                    }
                }
            }
        }

        // Apply buffer
        for(int r=0; r<ROWS; r++)
            for(int c=0; c<COLS; c++)
                grid[r][c] = grid_buffer[r][c];

        usleep(100000); // 100ms for smoother animation
    }

    printf("\nEpidemic has ended. Press Enter to return to menu...");
    getchar(); getchar(); 
}

int main()
{
    int choice;
    do{
    printf("_-_-_-_-_ MY FIRST C CELLULAR AUTOMATA _-_-_-_-_\n");
    printf("Menu:\n");
    printf("1.Blinker (Clock Oscillator)\n");
    printf("2.Glider\n");
    printf("3.Pulsar\n");
    printf("4.Stochastic Simulations\n");
    printf("5.Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);    

    switch(choice){
        case 1:
            Blinker(grid, 20, 30);
            rule_of_life(grid, grid_buffer);
            break;
            
        case 2:
            Glider(grid, 10, 10);
            rule_of_life(grid, grid_buffer);
            break;

        case 3:
            Pulsar(grid, 25, 25);
            rule_of_life(grid, grid_buffer);
            break;

        case 4:
            epidemic();
            break;

        case 5:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid choice. Exiting.\n");
            break;
    }
    }while (choice != 5);  
return 0;
}
