// binary_operators.c
//
// Scratch test of bit manipulation (read, set, clear, toggle a bit) and of
// splitting a 16-bit address into page and offset with shifts and masks.
//
// Author: Christian Pedrigal

#include <stdio.h>
#include <stdbool.h>


// Access specific bit
// Returns 1 if `bit` of `value` is set, else 0.
int accessBit(int value, int bit) {
    return  (value & (1 << bit)) != 0;
    // 1 << bit will move the "1" over to the desired bit position of interest
    // value & (1 << bit) will mask all the other bits to `0` except for the position of interest 
    // (value & (1 << bit)) != 0 will compare if the value is equal to 1 or 0
}

// Returns `num` with `bit` set to 1.
int setBit(int num, int bit) {
    return num | (1 << bit);
}
// Example: setBit(5, 1) -> 5 (binary 101) becomes 7 (binary 111)

// Returns `num` with `bit` cleared to 0.
int clearBit(int num, int bit) {
    return num & ~(1 << bit);
}
// Example: clearBit(5, 0) -> 5 (binary 101) becomes 4 (binary 100)


// Returns `num` with `bit` flipped.
int toggleBit(int num, int bit) {
    return num ^ (1 << bit);
}
// Example: toggleBit(5, 1) -> 5 (binary 101) becomes 7 (binary 111)


int main(int argc, char* argv[]) {
    int num = 65535; 
    int multiply_num = num << 0; // Mult
    int divided_num = multiply_num & 0x00FF ;//(0xFF << 5); // F = 2^4 = 16, FF =  2^8 = 256

    printf("Raw number: %d\t", num);
    printf("Multiply number: %d\t", multiply_num);
    printf("Divided number: %d\n", divided_num);

    int val = 8;
    char char1 = 'a';
    int pos = 4;
    printf("Number: %d, Bit Pos.: %d, Bit Value.: %d\n", 
                    char1, pos, accessBit(char1, pos));
    

    return 0;
}

