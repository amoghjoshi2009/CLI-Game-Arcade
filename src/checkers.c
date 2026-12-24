#include <stdio.h>
#include "utils.h"
#include "checkers.h"

static char a8='.',b8='b',c8='.',d8='b',e8='.',f8='b',g8='.',h8='b',a7='b',b7='.',c7='b',d7='.',e7='b',f7='.',g7='b',h7='.',a6='.',b6='b',c6='.',d6='b',e6='.',f6='b',g6='.',h6='b',a5='.',b5='.',c5='.',d5='.',e5='.',f5='.',g5='.',h5='.',a4='.',b4='.',c4='.',d4='.',e4='.',f4='.',g4='.',h4='.',a3='w',b3='.',c3='w',d3='.',e3='w',f3='.',g3='w',h3='.',a2='.',b2='w',c2='.',d2='w',e2='.',f2='w',g2='.',h2='w',a1='w',b1='.',c1='w',d1='.',e1='w',f1='.',g1='w',h1='.';
static char i_file, f_file;
static int i_rank, f_rank;

static void reset_board(void){a8='.',b8='b',c8='.',d8='b',e8='.',f8='b',g8='.',h8='b';a7='b',b7='.',c7='b',d7='.',e7='b',f7='.',g7='b',h7='.';a6='.',b6='b',c6='.',d6='b',e6='.',f6='b',g6='.',h6='b';a5='.',b5='.',c5='.',d5='.',e5='.',f5='.',g5='.',h5='.';a4='.',b4='.',c4='.',d4='.',e4='.',f4='.',g4='.',h4='.';a3='w',b3='.',c3='w',d3='.',e3='w',f3='.',g3='w',h3='.';a2='.',b2='w',c2='.',d2='w',e2='.',f2='w',g2='.',h2='w';a1='w',b1='.',c1='w',d1='.',e1='w',f1='.',g1='w',h1='.';}
static void print_board(void){
    printf("\n");
    printf("======================\n");
    printf("%c |%c %c %c %c %c %c %c %c| %c \n",'x','a','b','c','d','e','f','g','h','x');
    printf("______________________\n");
    printf("%d |%c %c %c %c %c %c %c %c| %d \n", 8 ,a8 ,b8 ,c8 ,d8 ,e8 ,f8 ,g8 ,h8 , 8 );
    printf("%d |%c %c %c %c %c %c %c %c| %d \n", 7 ,a7 ,b7 ,c7 ,d7 ,e7 ,f7 ,g7 ,h7 , 7 );
    printf("%d |%c %c %c %c %c %c %c %c| %d \n", 6 ,a6 ,b6 ,c6 ,d6 ,e6 ,f6 ,g6 ,h6 , 6 );
    printf("%d |%c %c %c %c %c %c %c %c| %d \n", 5 ,a5 ,b5 ,c5 ,d5 ,e5 ,f5 ,g5 ,h5 , 5 );
    printf("%d |%c %c %c %c %c %c %c %c| %d \n", 4 ,a4 ,b4 ,c4 ,d4 ,e4 ,f4 ,g4 ,h4 , 4 );
    printf("%d |%c %c %c %c %c %c %c %c| %d \n", 3 ,a3 ,b3 ,c3 ,d3 ,e3 ,f3 ,g3 ,h3 , 3 );
    printf("%d |%c %c %c %c %c %c %c %c| %d \n", 2 ,a2 ,b2 ,c2 ,d2 ,e2 ,f2 ,g2 ,h2 , 2 );
    printf("%d |%c %c %c %c %c %c %c %c| %d \n", 1 ,a1 ,b1 ,c1 ,d1 ,e1 ,f1 ,g1 ,h1 , 1 );
    printf("______________________\n");
    printf("%c |%c %c %c %c %c %c %c %c| %c \n",'x','a','b','c','d','e','f','g','h','x');
    printf("======================\n\n");
}
static char piecename(char file, int rank){
    int choice=10*(file-'a'+1) + rank;
    switch(choice){
		case 11: return a1;
		case 12: return a2;
		case 13: return a3;
		case 14: return a4;
		case 15: return a5;
		case 16: return a6;
		case 17: return a7;
		case 18: return a8;
		case 21: return b1;
		case 22: return b2;
		case 23: return b3;
		case 24: return b4;
		case 25: return b5;
		case 26: return b6;
		case 27: return b7;
		case 28: return b8;
		case 31: return c1;
		case 32: return c2;
		case 33: return c3;
		case 34: return c4;
		case 35: return c5;
		case 36: return c6;
		case 37: return c7;
		case 38: return c8;
		case 41: return d1;
		case 42: return d2;
		case 43: return d3;
		case 44: return d4;
		case 45: return d5;
		case 46: return d6;
		case 47: return d7;
		case 48: return d8;
		case 51: return e1;
		case 52: return e2;
		case 53: return e3;
		case 54: return e4;
		case 55: return e5;
		case 56: return e6;
		case 57: return e7;
		case 58: return e8;
		case 61: return f1;
		case 62: return f2;
		case 63: return f3;
		case 64: return f4;
		case 65: return f5;
		case 66: return f6;
		case 67: return f7;
		case 68: return f8;
		case 71: return g1;
		case 72: return g2;
		case 73: return g3;
		case 74: return g4;
		case 75: return g5;
		case 76: return g6;
		case 77: return g7;
		case 78: return g8;
		case 81: return h1;
		case 82: return h2;
		case 83: return h3;
		case 84: return h4;
		case 85: return h5;
		case 86: return h6;
		case 87: return h7;
		case 88: return h8;
		default: return '.';
    }
}
static void set_piece(char file, int rank, char piece){
    int choice=10*(file-'a'+1) + rank;
    switch(choice){
		case 11: a1=piece; break;
		case 12: a2=piece; break;
		case 13: a3=piece; break;
		case 14: a4=piece; break;
		case 15: a5=piece; break;
		case 16: a6=piece; break;
		case 17: a7=piece; break;
		case 18: a8=piece; break;
		case 21: b1=piece; break;
		case 22: b2=piece; break;
		case 23: b3=piece; break;
		case 24: b4=piece; break;
		case 25: b5=piece; break;
		case 26: b6=piece; break;
		case 27: b7=piece; break;
		case 28: b8=piece; break;
		case 31: c1=piece; break;
		case 32: c2=piece; break;
		case 33: c3=piece; break;
		case 34: c4=piece; break;
		case 35: c5=piece; break;
		case 36: c6=piece; break;
		case 37: c7=piece; break;
		case 38: c8=piece; break;
		case 41: d1=piece; break;
		case 42: d2=piece; break;
		case 43: d3=piece; break;
		case 44: d4=piece; break;
		case 45: d5=piece; break;
		case 46: d6=piece; break;
		case 47: d7=piece; break;
		case 48: d8=piece; break;
		case 51: e1=piece; break;
		case 52: e2=piece; break;
		case 53: e3=piece; break;
		case 54: e4=piece; break;
		case 55: e5=piece; break;
		case 56: e6=piece; break;
		case 57: e7=piece; break;
		case 58: e8=piece; break;
		case 61: f1=piece; break;
		case 62: f2=piece; break;
		case 63: f3=piece; break;
		case 64: f4=piece; break;
		case 65: f5=piece; break;
		case 66: f6=piece; break;
		case 67: f7=piece; break;
		case 68: f8=piece; break;
		case 71: g1=piece; break;
		case 72: g2=piece; break;
		case 73: g3=piece; break;
		case 74: g4=piece; break;
		case 75: g5=piece; break;
		case 76: g6=piece; break;
		case 77: g7=piece; break;
		case 78: g8=piece; break;
		case 81: h1=piece; break;
		case 82: h2=piece; break;
		case 83: h3=piece; break;
		case 84: h4=piece; break;
		case 85: h5=piece; break;
		case 86: h6=piece; break;
		case 87: h7=piece; break;
		case 88: h8=piece; break;
    }
}
static void intro(void){
    printf("    Welcome to CLI Checkers    \n");
    printf("===============================\n");
    printf("Player 1: White (w=man, W=King)\n");
    printf("Player 2: Black (b=man, B=King)\n");
    printf("Format: start end (Example: a3b4)\n");
    printf("Jump 2 squares diagonally to capture.\n");
}
static void input_validation(void){
    while(1){
        printf("Enter move: ");
        if(scanf(" %c%d%c%d", &i_file, &i_rank, &f_file, &f_rank) != 4){
            printf("Invalid format. Use format like a3b4.\n");
            flush_input();
            continue;
        }
        flush_input();
        if(i_file < 'a' || i_file > 'h' || f_file < 'a' || f_file > 'h' ||
           i_rank < 1 || i_rank > 8 || f_rank < 1 || f_rank > 8){
            printf("Invalid coordinates. Use files a-h and ranks 1-8.\n");
            continue;
        }
        break;
    }
}
static int is_own(char p, int c){
    if(c==1) return (p=='w' || p=='W');
    return (p=='b' || p=='B');
}
static int is_enemy(char p, int c){
    if(c==1) return (p=='b' || p=='B');
    return (p=='w' || p=='W');
}
static int move_validation(char sf, int sr, char df, int dr, char src, char dst, int c){
    int df_abs=df-sf;
    int dr_abs=dr-sr;
    int dr_raw=dr-sr;
    if(df_abs<0) df_abs=-df_abs;
    if(dr_abs<0) dr_abs=-dr_abs;
    if(!is_own(src, c)){
        printf("Invalid: pick your own piece.\n");
        return 0;
    }
    if(dst != '.'){
        printf("Invalid: destination square is occupied.\n");
        return 0;
    }
    if(src=='w' && dr_raw <= 0){
        printf("Invalid: white men can only move forward.\n");
        return 0;
    }
    if(src=='b' && dr_raw >= 0){
        printf("Invalid: black men can only move forward.\n");
        return 0;
    }
    if(df_abs==1 && dr_abs==1){
        return 1;
    }
    if(df_abs==2 && dr_abs==2){
        char mid_file=(char)((sf + df) / 2);
        int  mid_rank=(sr + dr) / 2;
        if(is_enemy(piecename(mid_file, mid_rank), c)){
            return 2;
        }
        printf("Invalid: no opponent piece to capture.\n");
        return 0;
    }
    printf("Invalid: move diagonally 1 square (or 2 to capture).\n");
    return 0;
}
static void game(void){
    int c=1;
    int white=12;
    int black=12;
    int flag=1;
    while(flag==1){
        if(c==1) printf("White (w/W) to play:\n");
        else       printf("Black (b/B) to play:\n");
        input_validation();
        char a=piecename(i_file, i_rank);
        char b=piecename(f_file, f_rank);
        int res=move_validation(i_file, i_rank, f_file, f_rank, a, b, c);
        if(res==0){continue;}
        set_piece(i_file, i_rank, '.');
        if(a=='w' && f_rank==8) a='W';
        if(a=='b' && f_rank==1) a='B';
        set_piece(f_file, f_rank, a);
        if(res==2){
            char mid_file=(char)((i_file + f_file) / 2);
            int  mid_rank=(i_rank + f_rank) / 2;
            set_piece(mid_file, mid_rank, '.');
            if(c==1) black--;
            else       white--;
        }
        clear_screen();
        intro();
        print_board();
        printf("Pieces Left -> White: %d | Black: %d\n\n", white, black);
        if(black==0){
            printf("Match is won by Player 1 (White)!\n\n");
            flag=0;
        }
        else if(white==0){
            printf("Match is won by Player 2 (Black)!\n\n");
            flag=0;
        }
        c *= -1;
    }
}
static void app(void){
    char next='y';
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
void run_checkers(void){
    app();
}