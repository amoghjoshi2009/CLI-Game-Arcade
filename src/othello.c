#include <stdio.h>
#include "utils.h"
#include "othello.h"

/* Two 64-bit bitboards for the 8x8 board (bit = row * 8 + col, row 0 = rank 1) */
static unsigned long long black_bb, white_bb;

static unsigned long long bit_at(int col, int row){
    return 1ULL << (row * 8 + col);
}

static char get_cell(int col, int row){
    unsigned long long m = bit_at(col, row);
    if(black_bb & m) return 'B';
    if(white_bb & m) return 'W';
    return '.';
}

static void reset_board(void){
    black_bb = bit_at(4, 4) | bit_at(3, 3); /* e5, d4 */
    white_bb = bit_at(3, 4) | bit_at(4, 3); /* d5, e4 */
}

static void print_board(void){
    int b_cnt = 0, w_cnt = 0;
    printf("\n    a b c d e f g h\n");
    printf("  +-----------------+\n");
    for(int r = 7; r >= 0; r--){
        printf("%d | ", r + 1);
        for(int c = 0; c < 8; c++){
            char ch = get_cell(c, r);
            if(ch == 'B') b_cnt++;
            else if(ch == 'W') w_cnt++;
            printf("%c ", ch);
        }
        printf("| %d\n", r + 1);
    }
    printf("  +-----------------+\n");
    printf("    a b c d e f g h\n");
    printf("Score -> B: %d | W: %d\n\n", b_cnt, w_cnt);
}

static int count_flips_dir(int col, int row, int dc, int dr, int player){
    char me  = (player == 1) ? 'B' : 'W';
    char opp = (player == 1) ? 'W' : 'B';
    int c = col + dc, r = row + dr, flips = 0;

    while(c >= 0 && c < 8 && r >= 0 && r < 8){
        char ch = get_cell(c, r);
        if(ch == opp){
            flips++;
        } else if(ch == me){
            return flips;
        } else {
            return 0;
        }
        c += dc;
        r += dr;
    }
    return 0;
}

static int is_legal(int col, int row, int player){
    if(get_cell(col, row) != '.') return 0;
    for(int dc = -1; dc <= 1; dc++){
        for(int dr = -1; dr <= 1; dr++){
            if(dc == 0 && dr == 0) continue;
            if(count_flips_dir(col, row, dc, dr, player) > 0) return 1;
        }
    }
    return 0;
}

static void place_and_flip(int col, int row, int player){
    unsigned long long m = bit_at(col, row);
    if(player == 1) black_bb |= m;
    else            white_bb |= m;

    for(int dc = -1; dc <= 1; dc++){
        for(int dr = -1; dr <= 1; dr++){
            if(dc == 0 && dr == 0) continue;
            int flips = count_flips_dir(col, row, dc, dr, player);
            int c = col + dc, r = row + dr;
            for(int i = 0; i < flips; i++){
                unsigned long long fm = bit_at(c, r);
                if(player == 1){
                    black_bb |= fm;
                    white_bb &= ~fm;
                } else {
                    white_bb |= fm;
                    black_bb &= ~fm;
                }
                c += dc;
                r += dr;
            }
        }
    }
}

static int has_legal_move(int player){
    for(int r = 0; r < 8; r++){
        for(int c = 0; c < 8; c++){
            if(is_legal(c, r, player)) return 1;
        }
    }
    return 0;
}

static int popcount64(unsigned long long bb){
    int count = 0;
    while(bb){
        bb &= (bb - 1);
        count++;
    }
    return count;
}

static void intro(void){
    printf("   Welcome to CLI Othello / Reversi   \n");
    printf("======================================\n");
    printf("Player 1: Black (B) - moves first\n");
    printf("Player 2: White (W)\n");
    printf("Enter coordinate like d3 to flank opponent discs.\n");
}

static void game(void){
    int player = 1, passes = 0;
    while(passes < 2){
        if(!has_legal_move(player)){
            printf("Player %d (%c) has no legal moves. Turn passed!\n",
                   player, (player == 1) ? 'B' : 'W');
            passes++;
            player = (player == 1) ? 2 : 1;
            continue;
        }
        passes = 0;

        char file;
        int rank;
        while(1){
            printf("Player %d (%c), enter move (e.g. d3): ",
                   player, (player == 1) ? 'B' : 'W');
            if(scanf(" %c%d", &file, &rank) != 2){
                printf("Invalid format. Use format like d3.\n");
                flush_input();
                continue;
            }
            flush_input();
            if(file < 'a' || file > 'h' || rank < 1 || rank > 8){
                printf("Out of bounds. Use files a-h and ranks 1-8.\n");
                continue;
            }
            int c = file - 'a', r = rank - 1;
            if(!is_legal(c, r, player)){
                printf("Illegal move: must flip at least one opponent disc.\n");
                continue;
            }
            place_and_flip(c, r, player);
            break;
        }

        clear_screen();
        intro();
        print_board();
        player = (player == 1) ? 2 : 1;
    }

    int b = popcount64(black_bb);
    int w = popcount64(white_bb);
    printf("Game Over! Final Score -> B: %d | W: %d\n", b, w);
    if(b > w) printf("Player 1 (Black) wins!\n\n");
    else if(w > b) printf("Player 2 (White) wins!\n\n");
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

void run_othello(void){
    app();
}