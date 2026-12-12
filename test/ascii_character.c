// ascii_character.c
//
// Scratch test: printing characters by ASCII code and why a `const char*`
// array element must point to a real char array rather than hold characters.
//
// Author: Christian Pedrigal

#include <stdlib.h>
#include <stdio.h>

#define NUM_STRINGS 5

// Create array of strings
const char* stringArray[NUM_STRINGS] = {
    "Hello",
    "My",
    "Name",
    "Is",
    "Christian"
};

int main(int argc, char* argv[]){

    // Print string
    printf("%s\n", stringArray[0]);

    // Print char according to ASCII index
    uint8_t char1 = 47;
    printf("ASCII index: %d, Letter: %c\n", char1, (char)char1);

    // Create character array
    char String[] = {(char)char1, 'h', '\0'}; // Note: Using single quotes

    // Update character array to string
    stringArray[0] = String; // address of String
    // Print modified string
    printf("%c\n", stringArray[2][1]);
    //
    // Why can't we directly update string array with character array?
    //
    // Because the fact that it is a character pointer array,
    // we cannot update pointer arrays with actual characters.
    //
    // This is becasue the strings are actually added by its 
    // pointer address!
    //
    // Therefore, we need to create an actual variable with data
    // and then pass its pointer to the string array.

    


    return 0;
}