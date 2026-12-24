#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "utils.h"
#include "mastermind.h"

static int s1, s2, s3, s4;

static void intro(void){
    printf("   Welcome to CLI Mastermind   \n");
    printf("===============================\n");
    printf("Crack the 4-digit secret code (digits 1-6, repeats allowed).\n");
    printf("You have 10 attempts.\n");
    printf("Feedback: '*' = exact match | 'o' = right digit, wrong spot\n\n");
}

static void read_code(int *a, int *b, int *c, int *d, const char *prompt){
    while(1){
        printf("%s", prompt);
        if(scanf("%d %d %d %d", a, b, c, d) != 4){
            printf("Invalid format. Enter 4 digits separated by spaces (e.g. 1 2 3 4).\n");
            flush_input();
            continue;
        }
        flush_input();
        if(*a<1||*a>6 || *b<1||*b>6 || *c<1||*c>6 || *d<1||*d>6){
            printf("Each digit must be between 1 and 6.\n");
            continue;
        }
        break;
    }
}

static int get_digit(int a, int b, int c, int d, int idx){
    if(idx == 0) return a;
    if(idx == 1) return b;
    if(idx == 2) return c;
    return d;
}

static void score_guess(int g1, int g2, int g3, int g4, int *exact, int *partial){
    int used_s = 0, used_g = 0;
    *exact = 0;
    *partial = 0;

    for(int i = 0; i < 4; i++){
        if(get_digit(g1,g2,g3,g4,i) == get_digit(s1,s2,s3,s4,i)){
            (*exact)++;
            used_s |= (1 << i);
            used_g |= (1 << i);
        }
    }
    for(int i = 0; i < 4; i++){
        if(used_g & (1 << i)) continue;
        int gd = get_digit(g1,g2,g3,g4,i);
        for(int j = 0; j < 4; j++){
            if(used_s & (1 << j)) continue;
            if(gd == get_digit(s1,s2,s3,s4,j)){
                (*partial)++;
                used_s |= (1 << j);
                break;
            }
        }
    }
}

static void game(void){
    printf("Select mode:\n  1. Single Player (vs Computer)\n  2. Two Player (Codemaker vs Codebreaker)\nChoice: ");
    int mode = read_int_range(1, 2);

    if(mode == 1){
        srand((unsigned int)time(NULL));
        s1 = (rand() % 6) + 1;
        s2 = (rand() % 6) + 1;
        s3 = (rand() % 6) + 1;
        s4 = (rand() % 6) + 1;
    } else {
        read_code(&s1, &s2, &s3, &s4, "Codemaker, enter secret 4-digit code (1-6): ");
        clear_screen();
        intro();
    }

    int won = 0;
    for(int attempt = 1; attempt <= 10; attempt++){
        int g1, g2, g3, g4, exact, partial;
        printf("Attempt %d/10 - ", attempt);
        read_code(&g1, &g2, &g3, &g4, "Enter guess (1-6): ");
        score_guess(g1, g2, g3, g4, &exact, &partial);

        printf("  %d %d %d %d  |  ", g1, g2, g3, g4);
        for(int i = 0; i < exact; i++)   putchar('*');
        for(int i = 0; i < partial; i++) putchar('o');
        if(exact == 0 && partial == 0)   printf("-");
        printf("\n");

        if(exact == 4){
            printf("\nCracked in %d attempt(s)! You win!\n\n", attempt);
            won = 1;
            break;
        }
    }

    if(!won){
        printf("\nOut of attempts! The secret code was: %d %d %d %d\n\n", s1, s2, s3, s4);
    }
}

static void app(void){
    char next = 'y';
    while(next != 'n' && next != 'N'){
        clear_screen();
        intro();
        game();
        printf("Play another game? (y/n): ");
        scanf(" %c", &next);
        flush_input();
    }
}

void run_mastermind(void){
    app();
}