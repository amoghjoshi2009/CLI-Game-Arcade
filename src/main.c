#include<stdio.h>
#include "utils.h"
#include "battleship.h"
#include "checkers.h"
#include "chess.h"
#include "connect4.h"
#include "mancala.h"
#include "mastermind.h"
#include "othello.h"
#include "tictactoe.h"

static void intro(){
		printf("            Welcome to CLI Game Arcade            \n");
		printf("==================================================\n");
		printf(" Developed by Amogh Joshi (First Year B.tech CSE) \n\n");
}

static void print_menu(void){
	printf("\n\n");
	printf("+---------------------------+\n");
	printf("|         Game Menu         |\n");
	printf("|---------------------------|\n");
	printf("| Choices |      Games      |\n");
	printf("|---------------------------|\n");
	printf("|    1    | chess           |\n");
	printf("|    2    | tictactoe       |\n");
	printf("|    3    | checkers        |\n");
	printf("|    4    | connect4        |\n");
	printf("|    5    | battleship      |\n");
	printf("|    6    | mancala         |\n");
	printf("|    7    | mastermind      |\n");
	printf("|    8    | othello         |\n");
	printf("|    9    | EXIT            |\n");
	printf("+---------------------------+\n");
}

static void game_call(int choice){
	switch(choice){
		case 1: run_chess();break;
		case 2: run_tictactoe();break;
		case 3: run_checkers();break;
		case 4: run_connect4();break;
		case 5: run_battleship();break;
		case 6: run_mancala();break;
		case 7: run_mastermind();break;
		case 8: run_othello();break;
		default: return;
	}
	return;
}

static void app(){
	while(1){
		clear_screen();
		intro();
		print_menu();
		printf("\nEnter your choice(1-9): ");
		int choice=read_int_range(1,9);
		if (choice == 9) {
			clear_screen();
			printf("Thankyou for playing......\n Press any key to exit.");
			flush_input();
			getchar();
			break;
		}
		game_call(choice);
	}
	return;
}

int main(){
	app();
	return 0;
}