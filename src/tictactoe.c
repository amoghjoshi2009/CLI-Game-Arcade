#include <stdio.h>
#include "utils.h"
#include "tictactoe.h"
static char b1='1',b2='2',b3='3',b4='4',b5='5',b6='6',b7='7',b8='8',b9='9';
static void reset_board(){b1='1',b2='2',b3='3',b4='4',b5='5',b6='6',b7='7',b8='8',b9='9';}
static void print_board() {
    printf("\n");
    printf(" %c | %c | %c \n", b1, b2, b3);
    printf("---|---|---\n");   
    printf(" %c | %c | %c \n", b4, b5, b6);
    printf("---|---|---\n");   
    printf(" %c | %c | %c \n", b7, b8, b9);
    printf("\n");
}
static char get_cell(int pos){
    switch(pos){
        case 1:return b1;
        case 2:return b2;
        case 3:return b3;
        case 4:return b4;
        case 5:return b5;
        case 6:return b6;
        case 7:return b7;
        case 8:return b8;
        case 9:return b9;
        default:return ' ';
    }
}
static void set_cell(int pos,char mark){
    switch(pos){
        case 1:b1=mark;break;
        case 2:b2=mark;break;
        case 3:b3=mark;break;
        case 4:b4=mark;break;
        case 5:b5=mark;break;
        case 6:b6=mark;break;
        case 7:b7=mark;break;
        case 8:b8=mark;break;
        case 9:b9=mark;break;
    }
}
static int check_win(char m){
    if(b1==m && b2==m && b3==m)return 1;
    if(b4==m && b5==m && b6==m)return 1;
    if(b7==m && b8==m && b9==m)return 1;
    if(b1==m && b4==m && b7==m)return 1;
    if(b2==m && b5==m && b8==m)return 1;
    if(b3==m && b6==m && b9==m)return 1;
    if(b1==m && b5==m && b9==m)return 1;
    if(b3==m && b5==m && b7==m)return 1;
    return 0;
}
static int input_validation(char mark){
    int pos;
    while (1) {
        printf("Player %c, enter cell (1-9): ",mark);
        if (scanf("%d",&pos)!= 1){
            printf("Invalid format. Enter a number from 1 to 9.\n");
            while(getchar()!='\n');
            continue;
        }
        if (pos<1||pos>9){
            printf("Invalid cell. Choose between 1 and 9.\n");
            while(getchar()!='\n');
            continue;
        }
        char current=get_cell(pos);
        if(current=='X'||current=='O'){
            printf("Cell %d is already taken.\n",pos);
            continue;
        }
        return pos;
    }
}
static void intro() {
    printf("   Welcome to CLI Tic-Tac-Toe   \n");
    printf("================================\n");
    printf("Player 1: X\n");
    printf("Player 2: O\n");
    printf("Enter a number (1-9) to place your mark.\n");
}
static void game() {
    int turn=1,moves=0;
    while(1){
        char mark=(turn==1) ? 'X' : 'O';
        int pos=input_validation(mark);
        set_cell(pos, mark);
        moves++;
		clear_screen();
		intro();
        print_board();
        if(check_win(mark)){
            printf("Player %c wins!\n\n", mark);
            break;
        }
        if(moves==9){
            printf("It's a draw!\n\n");
            break;
        }
        turn*=-1;
    }
}

static void app() {
    char next='y';
    while (next != 'n' && next != 'N') {
		clear_screen();
		intro();
        reset_board();
        print_board();
        game();
        printf("Play another game? (y/n): ");
        while (getchar() != '\n');
        scanf(" %c", &next);
    }
}
void run_tictactoe(){
	app();
	return;
}