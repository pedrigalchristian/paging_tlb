// project4.c
//
// This file mimics how a Page Table and TLB works. Physical memory is mimiced using characters.
//
// Author: Christian Pedrigal
// Email: cpedrigal@scu.edu
// Date: 06/03/2024
// Version: 0.0.1
//
// Overview:
//   - Physical memory is 256 frames of 256 random printable characters,
//     written to physical_memory.txt.
//   - Each logical address read from address.txt is split into a page number
//     (high byte) and offset (low byte).
//   - The page is looked up in a 16-entry TLB first; on a miss the page table
//     is used and the TLB entry is replaced in FIFO order.
//   - For each address the program prints the page, offset, TLB hit/miss,
//     frame, and the character stored there.
//
// Build and run: `make && ./project4.out > output.txt`

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUMBER_OF_LOGICAL_ADDRESSES 1000
#define PAGE_OR_FRAME_SIZE 256
#define PAGE_TABLE_SIZE 256
#define FRAME_TABLE_SIZE 256
#define TLB_SIZE 16
#define ASCII_TABLE_BEG 97
#define ASCII_TABLE_END 126

// Create Virtual Memory Space
struct LogicalAddress {
    int pageNumber;
    int offsetNumber;
};
typedef struct LogicalAddress LogicalAddress_t;
LogicalAddress_t VirtualMemory[NUMBER_OF_LOGICAL_ADDRESSES]; 

// Create Page Table
struct PageTableEntry {
    int valid;
    int frameNumber;
};
typedef struct PageTableEntry PageTableEntry_t;
PageTableEntry_t PageTable[PAGE_TABLE_SIZE];

// Create Memory Block
typedef char* PhysicalMemory_t;
PhysicalMemory_t PhysicalMemory[FRAME_TABLE_SIZE];

// Create TLB Entry
struct TLBEntry {
    int pageNumber;
    int frameNumber;
};
typedef struct TLBEntry TLBEntry_t;

// Create TLB Struct
struct TLB {
    TLBEntry_t TLBEntries[TLB_SIZE];
    int counter;
};
typedef struct TLB TLB_t;

// Generate random integer
// Returns a uniformly distributed integer in [min, max].
int randomInteger(int min, int max);

// Access Bit at position
// Declared but not used or defined (see test/binary_operators.c).
int accessBit(const char* value, int bit);

// Translate logical to phyiscal address
// Returns the frame number for logic_mem's page, consulting the TLB first and
// the page table on a miss (and then caching the result in the TLB, FIFO).
int translateAddress(LogicalAddress_t* logic_mem,
                    PageTableEntry_t* page_tbl,
                    TLB_t* tlb);


// Build physical memory, page table, and TLB, then translate every address in
// address.txt and print the results. Returns -1 if a file cannot be opened.
int main(int argc, char* argv[]) { 

    // Seed the random number generator
    srand(time(NULL));

    // Create File Reader
    FILE* fileptr;

    // Create State Variables
    // Input from File
    int logical_address = 0;
    // Line number for iteration
    int file_line_number = 0;

    fileptr = fopen("physical_memory.txt", "w");
    if (fileptr == NULL) {
        printf("Unable to open file.\n");
        return -1;  
    }
    // Initialize Physical Memory
    for (int i = 0; i < FRAME_TABLE_SIZE; i++) {
        
        // Allocate size of each individual string
        // 
        // Why do we need to do this?
        // Notice how in the next loop, we iterate for each character in
        // the char array, i.e. the 2nd dimension of the array.
        // However, we haven't specify the size of each string during
        // initialization of PhysicalMemory (see above). This means that
        // it is indeterminate on the size of being allocated to 
        // PhysicalMemory[i] when j iterates! The 'j' will essentially
        // force PhysicalMemory[i] to resize every time it iteratres...
        // In C, when we are not working with char* (aka string literals),
        // and instead with individual characters, we need to specify
        // in advance, the size of the char (or in this case) 2D char array.
        PhysicalMemory[i] = (PhysicalMemory_t)malloc(sizeof(char)*PAGE_OR_FRAME_SIZE);

        for (int j = 0; j < PAGE_OR_FRAME_SIZE; j++) {
            // Generate random character and append to physical memory
            PhysicalMemory[i][j] = (char)randomInteger(ASCII_TABLE_BEG, ASCII_TABLE_END);
        }

        // Write to file
        fprintf(fileptr, "%d: %s \n\n", i, PhysicalMemory[i]);
    }
    fclose(fileptr);


    // Initialize Page Table's PTE's Frame Numbers
    //
    // Note: This is a gross simplification of the frame number
    // being assigned to a page table entry. Usually, the next 
    // available frame number is allocated to the page table entry.
    // Here, we are simply mapping the frame number equal to 
    // the page table index.
    for (int i = 0; i < PAGE_TABLE_SIZE; i++) {
        PageTable[i].frameNumber = i;
    }

    // Create and Intialize TLB
    TLB_t tlb;
    tlb.counter = 0;
    for (int i = 0; i < TLB_SIZE; i++) {
        // Initialize TLB Entries to be
        // the first TLB_SIZE entries of Page Table
        tlb.TLBEntries[i].pageNumber = i;
        tlb.TLBEntries[i].frameNumber = PageTable[i].frameNumber;
    }

    // Open File
    fileptr = fopen("address.txt", "r");
    if (fileptr == NULL) {
        printf("Unable to open file.\n");
        return -1;
    }


    // Read 1 Line of File
    while (fscanf(fileptr, "%d", &logical_address) != EOF ){

        // Print line number
        printf("Line number: %5d\t", file_line_number);        

        // Print Logical Address (Objective #1)
        printf("Raw Input: %5d\t", logical_address);

        // Extract Page and Offset Number 
        VirtualMemory[file_line_number].pageNumber = logical_address >> 8;
        VirtualMemory[file_line_number].offsetNumber = logical_address & (0x00FF);

        // Print Page Number and Offset
        printf("Page Number: %3d\t",  VirtualMemory[file_line_number].pageNumber);
        printf("Page Offset: %3d\t", VirtualMemory[file_line_number].offsetNumber);

        
        // Map to Physical Address
        int frameNumber = translateAddress(
                                        &VirtualMemory[file_line_number],
                                        PageTable,
                                        &tlb
                                        );
        // Print Physical Address
        printf("Physical Address: %3d\t", frameNumber);
        
        // Get value of Physical Address
        char physical_value = PhysicalMemory[frameNumber]
        [VirtualMemory[file_line_number].offsetNumber];
        
        // Print physical value
        printf("Physical Value: %c\n", physical_value);

                                                
        // Iterate to next line
        file_line_number++;
    }

    fclose(fileptr);

    return 0;
}


int randomInteger(int min, int max) {
    return min + rand() % (max - min + 1);
}

int translateAddress(LogicalAddress_t* logic_mem,
                    PageTableEntry_t* page_tbl,
                    TLB_t* tlb) { 

    int frameNumber = -1;
    int isTLBMissed = 1;

    // Look at TLB (FIFO) first
    // Get size of TLB
    int tlb_size = sizeof(tlb->TLBEntries) / sizeof(tlb->TLBEntries[0]);
    // For each index in TLB
    for (int i = 0; i < tlb_size; i++) {
        // Check if TLB hit
        if (tlb->TLBEntries[i].pageNumber == logic_mem->pageNumber) {
            // TLB is Hit!
            isTLBMissed = 0;
            printf("TLB Hit!\t");
            frameNumber =  tlb->TLBEntries[i].frameNumber;
        }
    }

    // TLB Miss!
    if (isTLBMissed == 1) {

        printf("TLB Miss!\t");
        // Look at Page Table secondly since TLB miss
        for (int i = 0; i < PAGE_TABLE_SIZE; i++){
            if (i == logic_mem->pageNumber) {

                frameNumber = page_tbl[i].frameNumber;
            }
        }

        // FIFO implementation for TLB Miss
        // Replace first entry with page that needs to be inserted
        tlb->TLBEntries[tlb->counter].pageNumber = logic_mem->pageNumber;
        tlb->TLBEntries[tlb->counter].frameNumber = frameNumber;
        // Iterate TLB circularly
        tlb->counter = (tlb->counter + 1) % tlb_size;
    }


    return frameNumber;
};
