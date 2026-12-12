// random_integer.c
//
// Scratch test: generate a random lowercase letter with rand().
//
// Author: Christian Pedrigal

#include <stdlib.h>
#include <stdio.h>


// Returns a random integer in [min, max].
int random_integer(int min, int max) {
    return (int)(min + rand() % (max - min + 1));
    // How does this work?
    // 
    // rand() outputs between 0 to 32767
    // rand % anyNum outputs numbers from 0 to anyNum
    // rand % (max - min + 1) ouputs numbers from 1 to (max - min) qty
    // min + rand() % (max - min + 1) offsets the prev output to min
}

int main(int argc, char* argv[]){
    
    int value = 122;
    char char1 = (char)random_integer(97, value);
    printf("Random integer: %c\n", char1);

    return 0;
}