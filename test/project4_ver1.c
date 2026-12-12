// project4_ver1.c
//
// First draft of src/project4.c (paging and TLB simulation), kept for
// reference.
//
// Author: Christian Pedrigal

#include <stdio.h>
#include <stdlib.h>

#define NUMBER_OF_LOGICAL_ADDRESSES 1000
#define PAGE_OR_FRAME_SIZE 256
#define PAGE_TABLE_SIZE 256
#define FRAME_TABLE_SIZE 256
#define TLB_SIZE 16
#define ASCII_TABLE_SIZE 128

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
typedef const char* PhysicalMemory_t;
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
int randomInteger(int min, int max);

// Access Bit at position
int accessBit(const char* value, int bit);

// Translate logical to phyiscal address
int translateAddress(LogicalAddress_t* logic_mem,
                    PageTableEntry_t* page_tbl,
                    TLB_t* tlb);


int main(int argc, char* argv[]) { 

    // Create File Reader
    FILE* fileptr;

    // Create State Variables
    // Input from File
    int logical_address = 0;
    // Line number for iteration
    int file_line_number = 0;

    // Open File
    fileptr = fopen("address.txt", "r");
    if (fileptr == NULL) {
        printf("Unable to open file.\n");
        return -1;
    }


    // Initialize Physical Memory
    for (int i = 0; i < FRAME_TABLE_SIZE; i++) {
        // Add Random Ascii Character to Table
        char String[] = {(char)randomInteger(0, ASCII_TABLE_SIZE),
                        (char)randomInteger(0, ASCII_TABLE_SIZE),
                        '\0'};

        PhysicalMemory[i] = String;
    }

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
        int physical_value = accessBit(
                            PhysicalMemory[frameNumber],
                            VirtualMemory[file_line_number].offsetNumber
                                                                    );
        
        // Print physical value
        printf("Physical Value: %d\n", physical_value);

                                                
        // Iterate to next line
        file_line_number++;
    }

    return 0;
}

int accessBit(const char* value, int bit) {
    return  (*value & (1 << bit)) != 0;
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
