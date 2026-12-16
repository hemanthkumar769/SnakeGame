#include <stdio.h>
#include <windows.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>

//creating cordinates
typedef struct {int x, y;} coordinates;

//constant of color of text
#define BLUE 34
#define WHITE 97
#define RED 31
#define GREEN 32
#define YELLOW 33

//constants of size
#define ROW 25
#define COLLUMN 50

//function to get live key input and throw coresponding number
//d --> right--> 1
//a --> left--> 2
//w --> up--> 3
//s --> down--> 4
//or using arrow keys...
//key not pressed OR other keys pressed --> 0 
int getKeyDir(){
    int key;
    if (_kbhit())
    {
        key = _getch();
        if (key=='w'||key=='a'||key=='d'||key=='s')
        {
            if(key=='w') return 3;
            if(key=='a') return 2;
            if(key=='d') return 1;
            if(key=='s') return 4;
        }
        else if (key==0||key==224)
        {
            key = _getch();
            if(key==72) return 3;
            if(key==75) return 2;
            if(key==77) return 1;
            if(key==80) return 4;
        }
    }
    return 0;
}

//score at global scope
int score=0;
int totalScore = 0;
int wins = 0;
int totalGames = 0;

//increasing score function;
void incScore(int snakex, int snakey, coordinates *foodArray, int* foodCount){
    int position, ate=0;
    for (int i = 0; i < *foodCount; i++)
    {
        if (snakex == (foodArray+i)->x && snakey == (foodArray+i)->y)
        {
            score++;
            position=i;
            ate=1;
            break;
        }
    }
    //removing food coordinate from array
    if(!ate) return; 
    for (int i = position; i < *foodCount-1; i++)
    {
        (foodArray+i)->x = (foodArray+i+1)->x;
        (foodArray+i)->y = (foodArray+i+1)->y;
    }
    //decreasing food count
    (*foodCount)=(*foodCount)-1;
}

//function generates random number in given range
int giveRandomInRange(int min, int max){
    return min+(rand()%(max-min+1));
}

//print tail function
void printTail(coordinates* snake){
    int tempx, tempy;
    for (int i = 0; i < score; i++)
    {
        tempx = snake[i+1].x;
        tempy = snake[i+1].y;
        printf("\033[%dm\033[%d;%dH\xE2\x97\x8F\033[%dm",GREEN, tempy, tempx, YELLOW);
    }
}

//clear tail
void clearTail(coordinates* snake){
    int tempx, tempy;
    tempx = snake[score+1].x;
    tempy = snake[score+1].y;
    printf("\033[%d;%dH ",tempy, tempx);
}

int selfCollusionProof(int x, int y, int dir, coordinates* snake){
    if(dir==1) x++;
    if(dir==2) x--;
    if(dir==3) y--;
    if(dir==4) y++;
    for (int i = 0; i < score; i++)
        if(snake[i].x==x&&snake[i].y==y) return 0;
    return 1;
}

int selfCollided(coordinates* snake){
    for (int i = 0; i < score; i++)
        if (snake[0].x==snake[i+1].x && snake[0].y==snake[i+1].y)
            return 1; 
    return 0;
}

//function that starts new games and plays it while called
void gameLoop(int delay, int* direction, coordinates* snake, coordinates *foodArray, int *noOfFood){
    while(1){
        //pause program
        Sleep(delay);

        //getting user input
        int key=getKeyDir();
        *direction = (key==0||!selfCollusionProof(snake[0].x, snake[0].y, key, snake)||(score>0&&((key==2&&*direction==1)||(key==1&&*direction==2)||(key==3&&*direction==4)||(key==4&&*direction==3))))? *direction: key;

        //head position uppdate
        int tempx = snake[0].x;
        int tempy = snake[0].y;
        if (*direction==1) tempx++;
        else if (*direction==2) tempx--;
        else if (*direction==3) tempy--;
        else if (*direction==4) tempy++;
        
        //entering coordinates of snake in to array
        for (int i = score; i >=0; i--)
        {
            snake[i+1].x=snake[i].x;
            snake[i+1].y=snake[i].y;
        }
        snake[0].x=tempx;
        snake[0].y=tempy;

        //clear extra tail left
        clearTail(snake);
        //print the snake tail
        printTail(snake);
        //print the snake head
        printf("\033[%d;%dH\u2B24",snake[0].y, snake[0].x);

        //check if its on food and increase the score
        incScore(snake[0].x, snake[0].y, foodArray, noOfFood);
        //printing score
        printf("\033[%d;1HScore : %d",ROW+4, score); 

        //check wether food still exists
        if(*noOfFood==0){
            printf("\033[%d;5H\033[%dmWON THE GAME!!!",ROW+1, GREEN);
            wins++;
            break;
        }
        // checking if it hits boundary
        if (!(snake[0].x<COLLUMN) || !(snake[0].x>1) || !(snake[0].y<ROW) || !(snake[0].y>1) || selfCollided(snake))
        {
            printf("\033[%d;5H\033[%dmLOST THE GAME!!!", ROW+1, RED);
            break;
        }
    }
}

int main(){

    //seeding random function
    srand(time(NULL));

    //for using other charecters in terminal:-
        //--big dot(\u2B24)
        //--medium dot(\xE2\x97\x8F)
        //--small dot(\u2022)
    SetConsoleOutputCP(CP_UTF8);
    
    //clear the terminal
    printf("\033[2J");

    int toContinue = 1;
    

    while(toContinue){
        //clear the space
        for (int i = 1; i < ROW+6; i++)
            for (int j = 1; j < COLLUMN; j++)
                printf("\033[%d;%dH ", i, j);
        
        //drawing the boundary for game
        printf("\033[%dm", BLUE);                                               //blue
        printf("\033[1;1H");
        for (int i = 0; i < COLLUMN; i++) printf("-");                          //top border
        for(int i=0; i<ROW-1; i++) printf("\033[%d;1H|\033[%d;%dH|", i+2, i+2, COLLUMN);   //side border
        printf("\033[%d;1H", ROW);
        for (int i = 0; i < COLLUMN; i++) printf("-");                           //bottom border
        printf("\033[1;1H+\033[1;%dH+\033[%d;1H+\033[%d;%dH+", COLLUMN, ROW, ROW, COLLUMN); //corner..
        printf("\033[%dm", WHITE);                                         //white  
        
        //creating food position and printing 
        printf("\033[%dm", GREEN);                                           //green
        int noOfFood = giveRandomInRange(35, 40);
        coordinates foodArray[noOfFood];
        int tempx, tempy;
        for (int i = 0; i < noOfFood; i++)
        {
            tempx=giveRandomInRange(3, COLLUMN-3);
            tempy=giveRandomInRange(3, ROW-3);
            for (int j = 0; j < i; j++)
            {
                if (foodArray[j].x==tempx&&foodArray[j].y == tempy)
                {
                    tempx=giveRandomInRange(3, COLLUMN-3);
                    tempy=giveRandomInRange(3, ROW-3);
                    j=-1;        //just to start the loop again and start checking from again...
                }
            }
            foodArray[i] = (coordinates){tempx, tempy};
            printf("\033[%d;%dH\u2022", foodArray[i].y, foodArray[i].x);
        }
        printf("\033[%dm", WHITE);                                            //white
        
        // creating a snake array variable
        coordinates snake[noOfFood+2];
        
        //create initial position of snake
        printf("\033[%dm", YELLOW);                                            //yellow
        tempx=giveRandomInRange(3, COLLUMN-3);
        tempy=giveRandomInRange(3, ROW-3);
        for (int i = 0; i < noOfFood; i++)
        {
            if (foodArray[i].x==tempx&&foodArray[i].y == tempy)
            {
                tempx=giveRandomInRange(3, COLLUMN-3);
                tempy=giveRandomInRange(3, ROW-3);
                i=-1;
            }
        }
        snake[0]=(coordinates){tempx, tempy};
        printf("\033[%d;%dH\u2B24",snake[0].y, snake[0].x);
        
        //getting initial direction, from user
        int direction = 0;
        while(!direction){
            Sleep(2000); 
            direction=getKeyDir();
        }
        
        //other variables
        int delay = 200;
        
        //execute game loop
        gameLoop(delay, &direction, snake, foodArray, &noOfFood);

        
        //updating the games stats
        totalScore += score;
        score = 0;
        totalGames++;

        //printing game stats
        printf("\033[%dm\033[1;%dHGAME STATS\033[%dm\033[3;%dHTotal games played: %d\033[4;%dHTotal wins: %d\033[5;%dHTotal Score: %d",GREEN, COLLUMN+5, YELLOW, COLLUMN+5, totalGames, COLLUMN+5, wins, COLLUMN+5, totalScore);

        //checking wether to continoue
        printf("\033[%d;1HWanna continue? (Y/N)", ROW+3);
        while (1)
        {
            Sleep(1000);
            if (_kbhit())
            {
                char answer = _getch();
                if (answer == 'Y' || answer == 'y')
                    break;
                if (answer == 'N' || answer == 'n'){
                    toContinue = 0;
                    break;
                }
                else
                    printf("\033[%d;1HThats invalid man...", ROW+4);
                
            }
        }
        
        //increasing the speed as the game increases...
        if (totalGames>20)
            delay=100;
        else if (totalGames>15)
            delay=125;
        else if (totalGames>10)
            delay = 150;
        else if (totalGames>5)
            delay=175;
    }

    printf("\033[%d;1H", ROW+6); //last line
    fflush(stdout);       //for printing output in terminal as soon as reading the code
}
