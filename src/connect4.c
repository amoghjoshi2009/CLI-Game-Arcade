#include <stdio.h>
#include "utils.h"
#include "connect4.h"

/* 7x6 board stored in two 64-bit bitboards (bit = col * 6 + row, row 0 = bottom) */
static unsigned long long p1_bb, p2_bb;

static void reset_board(void){
    p1_bb = 0ULL;
    p2_bb = 0ULL;
}

static char get_cell(int col, int row){
    unsigned long long mask = 1ULL << (col * 6 + row);
    if(p1_bb & mask) return 'X';
    if(p2_bb & mask) return 'O';
    return '.';
}

static void print_board(void){
    printf("\n  1   2   3   4   5   6   7\n");
    printf("+---+---+---+---+---+---+---+\n");
    for(int r = 5; r >= 0; r--){
        printf("|");
        for(int c = 0; c < 7; c++){
            printf(" %c |", get_cell(c, r));
        }
        printf("\n+---+---+---+---+---+---+---+\n");
    }
    printf("\n");
}

static int drop_disc(int col, int player){
    unsigned long long occ = p1_bb | p2_bb;
    for(int r = 0; r < 6; r++){
        unsigned long long mask = 1ULL << (col * 6 + r);
        if(!(occ & mask)){
            if(player == 1) p1_bb |= mask;
            else            p2_bb |= mask;
            return r;
        }
    }
    return -1;
}

static int check_dir(int col, int row, int dc, int dr, char sym){
    int count = 0;
    int c = col, r = row;
    while(c >= 0 && c < 7 && r >= 0 && r < 6 && get_cell(c, r) == sym){
        count++;
        c += dc;
        r += dr;
    }
    c = col - dc;
    r = row - dr;
    while(c >= 0 && c < 7 && r >= 0 && r < 6 && get_cell(c, r) == sym){
        count++;
        c -= dc;
        r -= dr;
    }
    return count >= 4;
}

static int check_win(int col, int row, char sym){
    if(check_dir(col, row, 1, 0, sym))  return 1;
    if(check_dir(col, row, 0, 1, sym))  return 1;
    if(check_dir(col, row, 1, 1, sym))  return 1;
    if(check_dir(col, row, 1, -1, sym)) return 1;
    return 0;
}

static void intro(void){
    printf("   Welcome to CLI Connect Four   \n");
    printf("=================================\n");
    printf("Player 1: X\n");
    printf("Player 2: O\n");
    printf("Enter a column (1-7) to drop your disc.\n");
}

static void game(void){
    int player = 1, moves = 0;
    while(1){
        char sym = (player == 1) ? 'X' : 'O';
        printf("Player %d (%c), choose column (1-7): ", player, sym);
        int col = read_int_range(1, 7) - 1;
        int row = drop_disc(col, player);
        if(row == -1){
            printf("Column %d is full. Try another.\n", col + 1);
            continue;
        }
        moves++;
        clear_screen();
        intro();
        print_board();
        if(check_win(col, row, sym)){
            printf("Player %d (%c) wins!\n\n", player, sym);
            break;
        }
        if(moves == 42){
            printf("It's a draw!\n\n");
            break;
        }
        player *= -1;
    }
}

static void app(void){
    char next = 'y';
    while(next != 'n' && next != 'N'){
        clear_screen();
        intro();
        reset_board();
        print_board();
        game();
        printf("Play another game? (y/n): ");
        scanf(" %c", &next);
        flush_input();
    }
}

void run_connect4(void){
    app();
}