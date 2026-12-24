#include <stdio.h>
#include "utils.h"
#include "mancala.h"

/*
 * Pits 0..5  = Player 1 (bottom, left to right)
 * Pit  6     = Player 1 Store (right)
 * Pits 7..12 = Player 2 (top, right to left)
 * Pit  13    = Player 2 Store (left)
 */
static int p0,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12,p13;

static void reset_board(void){
    p0=p1=p2=p3=p4=p5=4;
    p6=0;
    p7=p8=p9=p10=p11=p12=4;
    p13=0;
}

static int get_pit(int idx){
    switch(idx){
        case 0: return p0; case 1: return p1; case 2: return p2; case 3: return p3;
        case 4: return p4; case 5: return p5; case 6: return p6; case 7: return p7;
        case 8: return p8; case 9: return p9; case 10: return p10; case 11: return p11;
        case 12: return p12; case 13: return p13;
        default: return 0;
    }
}

static void set_pit(int idx, int val){
    switch(idx){
        case 0: p0=val; break; case 1: p1=val; break; case 2: p2=val; break; case 3: p3=val; break;
        case 4: p4=val; break; case 5: p5=val; break; case 6: p6=val; break; case 7: p7=val; break;
        case 8: p8=val; break; case 9: p9=val; break; case 10: p10=val; break; case 11: p11=val; break;
        case 12: p12=val; break; case 13: p13=val; break;
    }
}

static void print_board(void){
    printf("\n       6   5   4   3   2   1   (P2 pits)\n");
    printf("+----+---+---+---+---+---+---+----+\n");
    printf("|    |%2d |%2d |%2d |%2d |%2d |%2d |    |\n", p12, p11, p10, p9, p8, p7);
    printf("| %2d |---|---|---|---|---|---| %2d |\n", p13, p6);
    printf("|    |%2d |%2d |%2d |%2d |%2d |%2d |    |\n", p0, p1, p2, p3, p4, p5);
    printf("+----+---+---+---+---+---+---+----+\n");
    printf("       1   2   3   4   5   6   (P1 pits)\n");
    printf("(P2 Store)                    (P1 Store)\n\n");
}

static int p1_side_sum(void){ return p0+p1+p2+p3+p4+p5; }
static int p2_side_sum(void){ return p7+p8+p9+p10+p11+p12; }

static void intro(void){
    printf("    Welcome to CLI Mancala    \n");
    printf("==============================\n");
    printf("Pick a pit (1-6) on your side to sow counter-clockwise.\n");
    printf("Land in your own store for an extra turn.\n");
    printf("Land in your own empty pit to capture the opposite pit.\n");
}

static void game(void){
    int player = 1;
    while(p1_side_sum() > 0 && p2_side_sum() > 0){
        printf("Player %d, choose pit (1-6): ", player);
        int choice = read_int_range(1, 6);
        int idx = (player == 1) ? (choice - 1) : (choice + 6);
        int seeds = get_pit(idx);
        if(seeds == 0){
            printf("That pit is empty. Choose another.\n");
            continue;
        }
        set_pit(idx, 0);
        int own_store = (player == 1) ? 6 : 13;
        int opp_store = (player == 1) ? 13 : 6;

        while(seeds > 0){
            idx = (idx + 1) % 14;
            if(idx == opp_store) continue;
            set_pit(idx, get_pit(idx) + 1);
            seeds--;
        }

        int extra_turn = 0;
        if(idx == own_store){
            extra_turn = 1;
        } else {
            int on_own_side = (player == 1 && idx >= 0 && idx <= 5) ||
                              (player == 2 && idx >= 7 && idx <= 12);
            if(on_own_side && get_pit(idx) == 1){
                int opp = 12 - idx;
                int captured = get_pit(opp);
                if(captured > 0){
                    set_pit(own_store, get_pit(own_store) + captured + 1);
                    set_pit(opp, 0);
                    set_pit(idx, 0);
                }
            }
        }

        clear_screen();
        intro();
        print_board();
        if(extra_turn && p1_side_sum() > 0 && p2_side_sum() > 0){
            printf("Last seed in your store! Player %d gets an extra turn.\n", player);
        } else {
            player = (player == 1) ? 2 : 1;
        }
    }

    /* Sweep remaining seeds */
    p6 += p1_side_sum();
    p13 += p2_side_sum();
    p0=p1=p2=p3=p4=p5=p7=p8=p9=p10=p11=p12=0;

    clear_screen();
    intro();
    print_board();
    printf("Final Score -> P1: %d | P2: %d\n", p6, p13);
    if(p6 > p13) printf("Player 1 wins!\n\n");
    else if(p13 > p6) printf("Player 2 wins!\n\n");
    else printf("It's a draw!\n\n");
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

void run_mancala(void){
    app();
}