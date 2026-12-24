#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

void clear_screen(void){system("cls");}
void flush_input(void){
    int c;
    while ((c=getchar())!='\n' && c!=EOF){}
}

int read_int_range(int min, int max){
    int value;
    while (1){
        if(scanf("%d",&value)!=1){
            printf("Invalid input. Please enter a number (%d-%d): ",min,max);
            flush_input();
            continue;
        }
        flush_input();
        if (value < min || value > max){
            printf("Out of range. Please enter a number (%d-%d): ", min, max);
            continue;
        }
        return value;
    }
}