#include <stdio.h>
#include "utils.h"
#include "battleship.h"

/* Four 64-bit bitboards (bit = row * 8 + col, 17 total ship cells per player) */
static unsigned long long p1_ships, p1_shots;
static unsigned long long p2_ships, p2_shots;

static unsigned long long bit_at(int col, int row){
    return 1ULL << (row * 8 + col);
}

static void reset_board(void){
    p1_ships = 0ULL; p1_shots = 0ULL;
    p2_ships = 0ULL; p2_shots = 0ULL;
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
    printf("    Welcome to CLI Battleship    \n");
    printf("=================================\n");
    printf("Symbols: ~ water | S ship | X hit | o miss\n");
    printf("Fleet: sizes 5, 4, 3, 3, 2 (17 total hits to win)\n\n");
}

static void print_single_board(unsigned long long ships, unsigned long long shots, int hide_ships){
    printf("    a b c d e f g h\n");
    printf("  +-----------------+\n");
    for(int r = 7; r >= 0; r--){
        printf("%d | ", r + 1);
        for(int c = 0; c < 8; c++){
            unsigned long long m = bit_at(c, r);
            if((shots & m) && (ships & m))      printf("X ");
            else if(shots & m)                  printf("o ");
            else if(!hide_ships && (ships & m)) printf("S ");
            else                                printf("~ ");
        }
        printf("| %d\n", r + 1);
    }
    printf("  +-----------------+\n");
    printf("    a b c d e f g h\n\n");
}

static void place_fleet(int player){
    unsigned long long ships = 0ULL;
    for(int s = 0; s < 5; s++){
        int len = (s == 0) ? 5 : (s == 1) ? 4 : (s == 2) ? 3 : (s == 3) ? 3 : 2;
        while(1){
            clear_screen();
            intro();
            printf("Player %d: Place your ship of length %d\n\n", player, len);
            print_single_board(ships, 0ULL, 0);

            char file, dir;
            int rank;
            printf("Enter start coord and direction (H/V), e.g. a1 H: ");
            if(scanf(" %c%d %c", &file, &rank, &dir) != 3){
                printf("Invalid format. Press Enter to retry...");
                flush_input();
                getchar();
                continue;
            }
            flush_input();
            if(file < 'a' || file > 'h' || rank < 1 || rank > 8 ||
               (dir != 'H' && dir != 'h' && dir != 'V' && dir != 'v')){
                printf("Invalid coord or direction (use a-h, 1-8, H/V). Press Enter...");
                getchar();
                continue;
            }

            int col = file - 'a', row = rank - 1;
            int dc = (dir == 'H' || dir == 'h') ? 1 : 0;
            int dr = (dir == 'V' || dir == 'v') ? 1 : 0;

            unsigned long long new_ship = 0ULL;
            int valid = 1;
            for(int i = 0; i < len; i++){
                int c = col + dc * i;
                int r = row + dr * i;
                if(c < 0 || c >= 8 || r < 0 || r >= 8){
                    valid = 0;
                    break;
                }
                unsigned long long m = bit_at(c, r);
                if(ships & m){
                    valid = 0;
                    break;
                }
                new_ship |= m;
            }
            if(!valid){
                printf("Ship goes out of bounds or overlaps. Press Enter to retry...");
                getchar();
                continue;
            }
            ships |= new_ship;
            break;
        }
    }

    if(player == 1) p1_ships = ships;
    else            p2_ships = ships;
}

static void game(void){
    place_fleet(1);
    clear_screen();
    printf("Player 1 fleet set! Press Enter to pass to Player 2...");
    getchar();

    place_fleet(2);
    clear_screen();
    printf("Both fleets set! Press Enter to start Player 1's turn...");
    getchar();

    int player = 1;
    while(1){
        unsigned long long my_ships  = (player == 1) ? p1_ships : p2_ships;
        unsigned long long opp_ships = (player == 1) ? p2_ships : p1_ships;
        unsigned long long my_shots  = (player == 1) ? p1_shots : p2_shots;
        unsigned long long opp_shots = (player == 1) ? p2_shots : p1_shots;

        clear_screen();
        intro();
        printf("Player %d's turn\n\n", player);
        printf("YOUR SHOTS (at enemy):\n");
        print_single_board(opp_ships, my_shots, 1);
        printf("YOUR SHIPS:\n");
        print_single_board(my_ships, opp_shots, 0);

        char file;
        int rank;
        while(1){
            printf("Enter target coordinate (e.g. d4): ");
            if(scanf(" %c%d", &file, &rank) != 2){
                printf("Invalid format. Use format like d4.\n");
                flush_input();
                continue;
            }
            flush_input();
            if(file < 'a' || file > 'h' || rank < 1 || rank > 8){
                printf("Out of bounds. Use a-h and 1-8.\n");
                continue;
            }
            unsigned long long m = bit_at(file - 'a', rank - 1);
            if(my_shots & m){
                printf("Already fired at %c%d. Pick another square.\n", file, rank);
                continue;
            }
            my_shots |= m;
            if(player == 1) p1_shots = my_shots;
            else            p2_shots = my_shots;

            if(opp_ships & m) printf("\nHIT at %c%d!\n", file, rank);
            else              printf("\nMISS at %c%d.\n", file, rank);
            break;
        }

        if(popcount64(my_shots & opp_ships) == 17){
            printf("\nAll enemy ships sunk! Player %d wins!\n\n", player);
            break;
        }

        printf("Press Enter to pass turn to Player %d...", (player == 1) ? 2 : 1);
        getchar();
        player = (player == 1) ? 2 : 1;
    }
}

static void app(void){
    char next = 'y';
    while(next != 'n' && next != 'N'){
        reset_board();
        game();
        printf("Play another game? (y/n): ");
        scanf(" %c", &next);
        flush_input();
    }
}

void run_battleship(void){
    app();
}