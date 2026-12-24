#include <stdio.h>
#include "utils.h"
#include "chess.h"

static char a8='r',b8='n',c8='b',d8='q',e8='k',f8='b',g8='n',h8='r',
            a7='p',b7='p',c7='p',d7='p',e7='p',f7='p',g7='p',h7='p',
            a6='.',b6='.',c6='.',d6='.',e6='.',f6='.',g6='.',h6='.',
            a5='.',b5='.',c5='.',d5='.',e5='.',f5='.',g5='.',h5='.',
            a4='.',b4='.',c4='.',d4='.',e4='.',f4='.',g4='.',h4='.',
            a3='.',b3='.',c3='.',d3='.',e3='.',f3='.',g3='.',h3='.',
            a2='P',b2='P',c2='P',d2='P',e2='P',f2='P',g2='P',h2='P',
            a1='R',b1='N',c1='B',d1='Q',e1='K',f1='B',g1='N',h1='R';

static char i_file, f_file;
static int i_rank, f_rank;

/* Castling rights flags (1 = still allowed, 0 = lost) */
static int w_king_moved, w_a_rook_moved, w_h_rook_moved;
static int b_king_moved, b_a_rook_moved, b_h_rook_moved;

static void reset_board(void){
    a8='r',b8='n',c8='b',d8='q',e8='k',f8='b',g8='n',h8='r';
    a7='p',b7='p',c7='p',d7='p',e7='p',f7='p',g7='p',h7='p';
    a6='.',b6='.',c6='.',d6='.',e6='.',f6='.',g6='.',h6='.';
    a5='.',b5='.',c5='.',d5='.',e5='.',f5='.',g5='.',h5='.';
    a4='.',b4='.',c4='.',d4='.',e4='.',f4='.',g4='.',h4='.';
    a3='.',b3='.',c3='.',d3='.',e3='.',f3='.',g3='.',h3='.';
    a2='P',b2='P',c2='P',d2='P',e2='P',f2='P',g2='P',h2='P';
    a1='R',b1='N',c1='B',d1='Q',e1='K',f1='B',g1='N',h1='R';

    w_king_moved = 0; w_a_rook_moved = 0; w_h_rook_moved = 0;
    b_king_moved = 0; b_a_rook_moved = 0; b_h_rook_moved = 0;
}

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
    int choice = 10*(file-'a'+1) + rank;
    switch(choice){
        case 11: return a1; case 12: return a2; case 13: return a3; case 14: return a4;
        case 15: return a5; case 16: return a6; case 17: return a7; case 18: return a8;
        case 21: return b1; case 22: return b2; case 23: return b3; case 24: return b4;
        case 25: return b5; case 26: return b6; case 27: return b7; case 28: return b8;
        case 31: return c1; case 32: return c2; case 33: return c3; case 34: return c4;
        case 35: return c5; case 36: return c6; case 37: return c7; case 38: return c8;
        case 41: return d1; case 42: return d2; case 43: return d3; case 44: return d4;
        case 45: return d5; case 46: return d6; case 47: return d7; case 48: return d8;
        case 51: return e1; case 52: return e2; case 53: return e3; case 54: return e4;
        case 55: return e5; case 56: return e6; case 57: return e7; case 58: return e8;
        case 61: return f1; case 62: return f2; case 63: return f3; case 64: return f4;
        case 65: return f5; case 66: return f6; case 67: return f7; case 68: return f8;
        case 71: return g1; case 72: return g2; case 73: return g3; case 74: return g4;
        case 75: return g5; case 76: return g6; case 77: return g7; case 78: return g8;
        case 81: return h1; case 82: return h2; case 83: return h3; case 84: return h4;
        case 85: return h5; case 86: return h6; case 87: return h7; case 88: return h8;
        default: return '.';
    }
}

static void set_piece(char file, int rank, char piece){
    int choice = 10*(file-'a'+1) + rank;
    switch(choice){
        case 11: a1=piece; break; case 12: a2=piece; break; case 13: a3=piece; break; case 14: a4=piece; break;
        case 15: a5=piece; break; case 16: a6=piece; break; case 17: a7=piece; break; case 18: a8=piece; break;
        case 21: b1=piece; break; case 22: b2=piece; break; case 23: b3=piece; break; case 24: b4=piece; break;
        case 25: b5=piece; break; case 26: b6=piece; break; case 27: b7=piece; break; case 28: b8=piece; break;
        case 31: c1=piece; break; case 32: c2=piece; break; case 33: c3=piece; break; case 34: c4=piece; break;
        case 35: c5=piece; break; case 36: c6=piece; break; case 37: c7=piece; break; case 38: c8=piece; break;
        case 41: d1=piece; break; case 42: d2=piece; break; case 43: d3=piece; break; case 44: d4=piece; break;
        case 45: d5=piece; break; case 46: d6=piece; break; case 47: d7=piece; break; case 48: d8=piece; break;
        case 51: e1=piece; break; case 52: e2=piece; break; case 53: e3=piece; break; case 54: e4=piece; break;
        case 55: e5=piece; break; case 56: e6=piece; break; case 57: e7=piece; break; case 58: e8=piece; break;
        case 61: f1=piece; break; case 62: f2=piece; break; case 63: f3=piece; break; case 64: f4=piece; break;
        case 65: f5=piece; break; case 66: f6=piece; break; case 67: f7=piece; break; case 68: f8=piece; break;
        case 71: g1=piece; break; case 72: g2=piece; break; case 73: g3=piece; break; case 74: g4=piece; break;
        case 75: g5=piece; break; case 76: g6=piece; break; case 77: g7=piece; break; case 78: g8=piece; break;
        case 81: h1=piece; break; case 82: h2=piece; break; case 83: h3=piece; break; case 84: h4=piece; break;
        case 85: h5=piece; break; case 86: h6=piece; break; case 87: h7=piece; break; case 88: h8=piece; break;
    }
}

static void intro(void){
    printf("     Welcome to CLI Chess     \n");
    printf("==============================\n");
    printf("Player 1: White (P N B R Q K)\n");
    printf("Player 2: Black (p n b r q k)\n");
    printf("Format: start end (Example: e2e4)\n");
    printf("Castling: move king 2 squares (e1g1, e1c1, e8g8, e8c8)\n");
}

static void input_validation(void){
    while(1){
        printf("Enter move: ");
        if(scanf(" %c%d%c%d", &i_file, &i_rank, &f_file, &f_rank) != 4){
            printf("Invalid format. Use format like e2e4.\n");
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

static int is_white(char p){
    return (p >= 'A' && p <= 'Z');
}

static int is_black(char p){
    return (p >= 'a' && p <= 'z');
}

static int is_own(char p, int c){
    return (c == 1) ? is_white(p) : is_black(p);
}

static int is_enemy(char p, int c){
    return (c == 1) ? is_black(p) : is_white(p);
}

static int path_clear(char sf, int sr, char df, int dr){
    int f_step = 0, r_step = 0;
    if(df > sf) f_step = 1;
    else if(df < sf) f_step = -1;
    if(dr > sr) r_step = 1;
    else if(dr < sr) r_step = -1;

    char cf = (char)(sf + f_step);
    int  cr = sr + r_step;
    while(cf != df || cr != dr){
        if(piecename(cf, cr) != '.'){
            return 0;
        }
        cf = (char)(cf + f_step);
        cr += r_step;
    }
    return 1;
}

/* Checks whether piece at (sf, sr) geometrically attacks (df, dr) */
static int pseudo_legal(char sf, int sr, char df, int dr, char src, char dst, int c){
    int df_raw = df - sf;
    int dr_raw = dr - sr;
    int df_abs = (df_raw < 0) ? -df_raw : df_raw;
    int dr_abs = (dr_raw < 0) ? -dr_raw : dr_raw;

    if(sf == df && sr == dr) return 0;
    if(!is_own(src, c)) return 0;
    if(is_own(dst, c)) return 0;

    switch(src){
        case 'P':
            if(df_raw == 0 && dr_raw == 1 && dst == '.') return 1;
            if(df_raw == 0 && dr_raw == 2 && sr == 2 && dst == '.' &&
               piecename(sf, 3) == '.') return 1;
            if(df_abs == 1 && dr_raw == 1 && is_enemy(dst, c)) return 1;
            return 0;

        case 'p':
            if(df_raw == 0 && dr_raw == -1 && dst == '.') return 1;
            if(df_raw == 0 && dr_raw == -2 && sr == 7 && dst == '.' &&
               piecename(sf, 6) == '.') return 1;
            if(df_abs == 1 && dr_raw == -1 && is_enemy(dst, c)) return 1;
            return 0;

        case 'N':
        case 'n':
            return (df_abs == 2 && dr_abs == 1) || (df_abs == 1 && dr_abs == 2);

        case 'B':
        case 'b':
            return (df_abs == dr_abs) && path_clear(sf, sr, df, dr);

        case 'R':
        case 'r':
            return (sf == df || sr == dr) && path_clear(sf, sr, df, dr);

        case 'Q':
        case 'q':
            return ((sf == df || sr == dr) || (df_abs == dr_abs)) &&
                   path_clear(sf, sr, df, dr);

        case 'K':
        case 'k':
            return (df_abs <= 1 && dr_abs <= 1);

        default:
            return 0;
    }
}

/* Returns 1 if square (tf, tr) is attacked by player 'attacker' (1 or -1) */
static int is_square_attacked(char tf, int tr, int attacker){
    char target = piecename(tf, tr);
    for(char sf = 'a'; sf <= 'h'; sf++){
        for(int sr = 1; sr <= 8; sr++){
            char p = piecename(sf, sr);
            if(!is_own(p, attacker)) continue;
            if(p == 'P'){
                int df_abs = (tf > sf) ? (tf - sf) : (sf - tf);
                if(df_abs == 1 && (tr - sr) == 1) return 1;
            } else if(p == 'p'){
                int df_abs = (tf > sf) ? (tf - sf) : (sf - tf);
                if(df_abs == 1 && (tr - sr) == -1) return 1;
            } else if(pseudo_legal(sf, sr, tf, tr, p, target, attacker)){
                return 1;
            }
        }
    }
    return 0;
}

static int is_in_check(int c){
    char king = (c == 1) ? 'K' : 'k';
    char kf = 0;
    int kr = 0;

    for(char f = 'a'; f <= 'h'; f++){
        for(int r = 1; r <= 8; r++){
            if(piecename(f, r) == king){
                kf = f;
                kr = r;
            }
        }
    }
    if(kf == 0) return 0;
    return is_square_attacked(kf, kr, -c);
}

static int can_castle(char sf, int sr, char df, int dr, int c){
    if(c == 1 && sf == 'e' && sr == 1 && dr == 1 && !w_king_moved){
        if(is_in_check(1)) return 0;
        /* Kingside */
        if(df == 'g' && !w_h_rook_moved && piecename('h', 1) == 'R' &&
           piecename('f', 1) == '.' && piecename('g', 1) == '.' &&
           !is_square_attacked('f', 1, -1) && !is_square_attacked('g', 1, -1)){
            return 1;
        }
        /* Queenside */
        if(df == 'c' && !w_a_rook_moved && piecename('a', 1) == 'R' &&
           piecename('b', 1) == '.' && piecename('c', 1) == '.' &&
           piecename('d', 1) == '.' &&
           !is_square_attacked('d', 1, -1) && !is_square_attacked('c', 1, -1)){
            return 1;
        }
    }
    if(c == -1 && sf == 'e' && sr == 8 && dr == 8 && !b_king_moved){
        if(is_in_check(-1)) return 0;
        /* Kingside */
        if(df == 'g' && !b_h_rook_moved && piecename('h', 8) == 'r' &&
           piecename('f', 8) == '.' && piecename('g', 8) == '.' &&
           !is_square_attacked('f', 8, 1) && !is_square_attacked('g', 8, 1)){
            return 1;
        }
        /* Queenside */
        if(df == 'c' && !b_a_rook_moved && piecename('a', 8) == 'r' &&
           piecename('b', 8) == '.' && piecename('c', 8) == '.' &&
           piecename('d', 8) == '.' &&
           !is_square_attacked('d', 8, 1) && !is_square_attacked('c', 8, 1)){
            return 1;
        }
    }
    return 0;
}

/*
 * Returns:
 *   0 = illegal
 *   1 = valid normal move
 *   2 = valid castling move
 */
static int move_validation(char sf, int sr, char df, int dr, char src, char dst, int c){
    if(sf == df && sr == dr){
        return 0;
    }
    if(!is_own(src, c)){
        return 0;
    }
    if(is_own(dst, c)){
        return 0;
    }

    if((src == 'K' || src == 'k') && can_castle(sf, sr, df, dr, c)){
        return 2;
    }

    if(!pseudo_legal(sf, sr, df, dr, src, dst, c)){
        return 0;
    }

    /* Temporarily make move and reject if own king is left in check */
    set_piece(sf, sr, '.');
    set_piece(df, dr, src);
    int illegal = is_in_check(c);
    set_piece(sf, sr, src);
    set_piece(df, dr, dst);

    if(illegal) return 0;
    return 1;
}

static int has_any_legal_move(int c){
    for(char sf = 'a'; sf <= 'h'; sf++){
        for(int sr = 1; sr <= 8; sr++){
            char src = piecename(sf, sr);
            if(!is_own(src, c)) continue;
            for(char df = 'a'; df <= 'h'; df++){
                for(int dr = 1; dr <= 8; dr++){
                    char dst = piecename(df, dr);
                    if(move_validation(sf, sr, df, dr, src, dst, c) > 0){
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

static char promote_pawn(int c){
    char choice;
    while(1){
        printf("Promote pawn to (Q/R/B/N): ");
        if(scanf(" %c", &choice) != 1){
            flush_input();
            continue;
        }
        flush_input();
        if(choice == 'Q' || choice == 'q') return (c == 1) ? 'Q' : 'q';
        if(choice == 'R' || choice == 'r') return (c == 1) ? 'R' : 'r';
        if(choice == 'B' || choice == 'b') return (c == 1) ? 'B' : 'b';
        if(choice == 'N' || choice == 'n') return (c == 1) ? 'N' : 'n';
        printf("Invalid choice. Enter Q, R, B, or N.\n");
    }
}

static void game(void){
    int c = 1;
    int flag = 1;

    while(flag == 1){
        if(is_in_check(c)){
            if(!has_any_legal_move(c)){
                if(c == 1) printf("Checkmate! Player 2 (Black) wins!\n\n");
                else       printf("Checkmate! Player 1 (White) wins!\n\n");
                break;
            }
            printf("CHECK!\n");
        } else if(!has_any_legal_move(c)){
            printf("Stalemate! It's a draw!\n\n");
            break;
        }

        if(c == 1) printf("White (P N B R Q K) to play:\n");
        else       printf("Black (p n b r q k) to play:\n");

        input_validation();
        char a = piecename(i_file, i_rank);
        char b = piecename(f_file, f_rank);

        int res = move_validation(i_file, i_rank, f_file, f_rank, a, b, c);
        if(res == 0){
            printf("Illegal move. Try again.\n");
            continue;
        }

        /* Execute move */
        set_piece(i_file, i_rank, '.');

        if(res == 2){
            /* Move rook for castling */
            if(f_file == 'g'){
                set_piece('h', f_rank, '.');
                set_piece('f', f_rank, (c == 1) ? 'R' : 'r');
            } else if(f_file == 'c'){
                set_piece('a', f_rank, '.');
                set_piece('d', f_rank, (c == 1) ? 'R' : 'r');
            }
        }

        /* Pawn promotion */
        if(a == 'P' && f_rank == 8) a = promote_pawn(1);
        if(a == 'p' && f_rank == 1) a = promote_pawn(-1);

        set_piece(f_file, f_rank, a);

        /* Update castling rights */
        if(i_file == 'e' && i_rank == 1) w_king_moved = 1;
        if(i_file == 'a' && i_rank == 1) w_a_rook_moved = 1;
        if(i_file == 'h' && i_rank == 1) w_h_rook_moved = 1;
        if(i_file == 'e' && i_rank == 8) b_king_moved = 1;
        if(i_file == 'a' && i_rank == 8) b_a_rook_moved = 1;
        if(i_file == 'h' && i_rank == 8) b_h_rook_moved = 1;

        clear_screen();
        intro();
        print_board();

        c *= -1;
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

void run_chess(void){
    app();
}