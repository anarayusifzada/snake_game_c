#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>


struct obstacle                                                                         //keeps the initial and final coordinates of the obstacles
{
    int x0, y0, x1, y1;
};

struct Snake                                                                            // keeps information about snake
{
    int length;
    int body[400][2];                                                                   // array that holds 400 pairs of coordinates
    char move;                                                                          // WASD directions
};


int MoveCount = 0;                                                                      // Is incremented after each move - will be used in toggle obstacles
bool visibleobs = true;                                                                 //determines whether the obstacles are visible

int** createGrid(int width, int height, struct obstacle* obstacles, int obstacleCount)  //created 2d dynamic array 
{
    int** grid = malloc(height * sizeof(int*));
    for (int i = 0; i < height; i++)
    {
        grid[i] = malloc(width * sizeof(int));
        for (int j = 0; j < width; j++)
        {
            grid[i][j] = '.';                                                                                                                  
        }
    }



    for (int i = 0; i<height; i++)
    {
        for (int j = 0; j<width; j++)
        {
            if (i==0 || i == height - 1 || j ==0 || j == width -1)
            {
                grid[i][j]='#';
            }
        }
    }

    for (int i = 0; i < obstacleCount; i++)
    {
        struct obstacle ob = obstacles[i];
        if (ob.x0 == ob.x1)
        {
            for (int y = ob.y0; y <= ob.y1; y++) 
            {
                grid[y][ob.x0] = 'O';
            }
        } 
        else
        {
            for (int x = ob.x0; x <= ob.x1; x++)
            {
            grid[ob.y0][x] = 'O';
            }
        }
    }
    return grid;
}

void printGrid(int** grid, int height, int width)                                       //function to print the grid 
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            printf("%3c", grid[i][j]);
        }
        printf("\n");
    }
}

void toggleObstacles(int** grid, struct obstacle* obstacles, int obstacleCount)         //function to toggle the obstacles
{
    visibleobs = !visibleobs;                                                           //changes bool so after 10 moves O -> . or . -> O happens

    for (int i = 0; i < obstacleCount; i++)
    {
        struct obstacle ob = obstacles[i];
        if (ob.x0 == ob.x1)                                                             //checks if the obstacle is horizontal
        {
            for (int y = ob.y0; y <= ob.y1; y++)
            {
                if (visibleobs)
                {
                    grid[y][ob.x0] = 'O';
                }
                else
                {
                    grid[y][ob.x0] = '.';
                }
            }
        }
        else                                                                            // check if the obstacle is placed vertically
        {
            for (int x = ob.x0; x <= ob.x1; x++)
            {
                if (visibleobs)
                {
                    grid[ob.y0][x] = 'O';
                }
                else
                {
                    grid[ob.y0][x] = '.';
                }
                
            }
        }
    }
}

void placeSnake(int** grid, struct Snake* snake)                                        // puts S to the coordinates depending on the length of snake
{
    for (int i = 0; i < snake->length; i++)
    {
        grid[snake->body[i][0]][snake->body[i][1]] = 'S';
    }
}


void placeFood(int** grid, int height, int width)                                       //places food randomly to the grid
{
    int x, y;
    do {
        x = rand() % (width - 2) + 1;
        y = rand() % (height - 2) + 1;
    } while (grid[y][x] != '.');
    grid[y][x] = 'F';
}


bool updateSnake(int** grid, struct Snake* snake, int height, int width, struct obstacle* obstacles, int obstacleCount) 
{
    int newY = snake->body[0][0];                                                       // keeps the head positions of the snake
    int newX = snake->body[0][1];

    
    if (snake->move == 'W')                                                             //changes the coordinate of the head after each input
    {
        newY--;
    }
    else if (snake->move == 'S') 
    {
        newY++;
    }
    else if (snake->move == 'A') 
    {
        newX--;
    }
    else if (snake->move == 'D') 
    {
        newX++;
    }



    if (grid[newY][newX] == '#' || grid[newY][newX] == 'S')                             //checks collision with wall
    {
        return false;                                                                   // game over
    }

    for (int i = 0; i < obstacleCount; i++)
    {
        struct obstacle ob = obstacles[i];     
        if ((ob.x0 == ob.x1 && newX == ob.x0 && newY >= ob.y0 && newY <= ob.y1) || 
            (ob.y0 == ob.y1 && newY == ob.y0 && newX >= ob.x0 && newX <= ob.x1))        //checks collision with horizontal and vertical obstacles
        {
            return false;                                                               // game over
        }
    }

    bool ateFood = (grid[newY][newX] == 'F');

    
    if (!ateFood)                                                                       //if the snake doesn't eat food
    {
        int tailY = snake->body[snake->length - 1][0];                                  //takes the old coordinates of the tail
        int tailX = snake->body[snake->length - 1][1];
        grid[tailY][tailX] = '.';                                                       // clears the old tail
    }
    else
    {
        
        snake->length += 2;                                                             // increment length by 2
        placeFood(grid, height, width);                                                 // adds new food to the grid
    }   
                                                                                     
    for (int i = snake->length - 1; i > 0; i--)                                         // Moves the body
    {
        if (i < 400)
        { 
            snake->body[i][0] = snake->body[i - 1][0];
            snake->body[i][1] = snake->body[i - 1][1];
        }
    }
    snake->body[0][0] = newY;
    snake->body[0][1] = newX;

    
    for (int i = 0; i < snake->length; i++)                                             // Update the grid with the new snake position
    {
        grid[snake->body[i][0]][snake->body[i][1]] = 'S';
    }
    

    return true;                                                                        // Game continues
}


void freeGrid(int** grid, int height)
{
    for (int i = 0; i < height; i++)
    {
        free(grid[i]);
    }
    free(grid);
}


int main()
{


    int height = 20;
    int width = 20;
    int snakelength = 1;

    srand(time(NULL)); 

    struct obstacle obstacles[] =
    {
        {.x0 = 13, .y0 = 4, .x1 = 13, .y1 = 7},
        {.x0 = 4, .y0 = 2, .x1 = 8, .y1 = 2},
        {.x0 = 3, .y0 = 10, .x1 = 3, .y1 = 12},
        {.x0 = 7, .y0 = 15, .x1 = 12, .y1 = 15}
    };

    int obstacleCount = sizeof(obstacles) / sizeof(obstacles[0]);
    int** grid = createGrid(width, height, obstacles, obstacleCount);

    struct Snake snake = {.length = snakelength, .move = 'D', .body = {{10, 10}}};
    placeSnake(grid, &snake);
    placeFood(grid, height, width);

    while (true)
    {
        printGrid(grid, height, width);

        
        char input;
        

    do {
        printf("Enter direction (W/A/S/D): ");
        scanf(" %c", &input);
        if (input != 'W' && input != 'A' && input != 'S' && input != 'D')
        {
            printf("Please enter W A S D \n");
        }
    } while (input != 'W' && input != 'A' && input != 'S' && input != 'D');

    snake.move = input;


        if (!updateSnake(grid, &snake, height, width, obstacles, obstacleCount))
        { 
        break;
        }

        MoveCount++;
        if (MoveCount % 10 == 0)
        {
            toggleObstacles(grid, obstacles, obstacleCount);
        }

        if (snake.length >= (width - 2) * (height - 2))
        {
            printf("You win! Snake filled the grid.\n");
            break;
        }
    }

    printf("Game Over! Final score: %d\n", snake.length);
    freeGrid(grid, height);
    return 0;

}