# paging_tlb

A C simulation of virtual-to-physical address translation with a page table
and a translation lookaside buffer (TLB), written for an operating systems
course project.

## How it works

| Piece | Size | Model |
|---|---|---|
| Logical address | 16 bits | High byte = page number, low byte = offset |
| Page table | 256 entries | Page *n* maps to frame *n* (simplified) |
| TLB | 16 entries | Searched first; on a miss the entry is replaced FIFO |
| Physical memory | 256 frames x 256 bytes | Random printable characters (`a` to `~`) |

For each address in `address.txt` the program prints the page number,
offset, whether the TLB hit or missed, the frame, and the character stored
at that physical address. The generated memory contents are written to
`physical_memory.txt`, so the answers can be checked by hand.

## Build and run

```bash
make
./project4.out > output.txt
```

The program reads `address.txt` (one decimal logical address per line) and
writes `physical_memory.txt` in the current directory. A sample
`output.txt` is included. Because memory is random, each run gives
different characters.

`make clean` removes build output.

## Repository layout

```
.
├── Makefile
├── src/project4.c          # The simulator
├── address.txt             # 1000 logical addresses to translate
├── output.txt              # Sample program output
├── physical_memory.txt     # Sample memory dump
└── test/                   # Scratch programs used while learning C
    ├── project4_ver1.c     # First draft of the simulator
    ├── binary_operators.c  # Bit masks and shifts
    ├── random_integer.c    # rand() in a range
    └── ascii_character.c   # Characters and string pointers
```

Build one test program with, for example:

```bash
make TEST=1 SOURCES=test/binary_operators.c
```

## Known limitations

- Frame contents are not null-terminated, so the `%s` dump to
  `physical_memory.txt` can print past the end of each frame.
- `make TEST=1` without `SOURCES` fails because every test has its own
  `main()`.

## Author

Christian Pedrigal
