# Multi-Algorithm Dynamic Memory Allocator

A comprehensive command-line memory management system implemented in C that simulates dynamic memory allocation using linked list data structures. This project implements three classic memory allocation algorithms: First Fit, Best Fit, and Worst Fit, providing a practical demonstration of operating system memory management concepts. The system offers an interactive interface for managing memory allocation, deallocation, and compaction operations, making it an excellent educational tool for understanding how operating systems handle memory resources.

## Overview

This memory allocator manages a contiguous memory space divided into blocks that can be either allocated to processes or free (holes). The system maintains a linked list of memory blocks, where each block tracks its starting address, size, allocation status, and associated process ID. When a process requests memory, the allocator searches through available free blocks using one of three algorithms to find the most suitable location. The system handles memory fragmentation through automatic merging of adjacent free blocks during deallocation and provides a compaction feature to reorganize memory layout.

## Features

- **Multiple Allocation Algorithms**: Supports three different memory allocation strategies, each with unique characteristics:
  - **First Fit (F)**: Allocates memory from the first available hole that is large enough. This algorithm is fast but may lead to external fragmentation over time.
  - **Best Fit (B)**: Allocates memory from the smallest hole that can accommodate the request. This minimizes wasted space but requires scanning all available blocks.
  - **Worst Fit (W)**: Allocates memory from the largest available hole. This strategy leaves larger remaining fragments, potentially useful for future allocations.

- **Memory Operations**:
  - **Allocation (RQ)**: Request memory allocation for a process with specified size and algorithm. The system automatically splits blocks if the selected hole is larger than required.
  - **Deallocation (RL)**: Release memory allocated to a process, with automatic merging of adjacent free blocks to reduce fragmentation.
  - **Status Display (STAT)**: View current memory layout showing all allocated and free blocks with their address ranges and associated process IDs.
  - **Compaction (C)**: Defragment memory by moving all allocated blocks to the beginning and consolidating free space into a single contiguous block at the end.

- **Interactive Command-Line Interface**: User-friendly shell interface for managing memory operations with real-time feedback and error handling.

## Usage

Compile the program:
```bash
gcc starter-code.c -o allocator
```

Run with initial memory size:
```bash
./allocator <memory_size>
```

### Commands

- `RQ <PID> <size> <algorithm>` - Allocate memory (algorithm: F, B, or W)
- `RL <PID>` - Release memory for a process
- `STAT` - Display current memory status
- `C` - Compact memory
- `exit` - Exit the program

## Technical Details

The implementation uses a linked list structure where each node represents a memory block. When allocating memory, the system searches through available holes based on the selected algorithm. If a block is larger than requested, it is split, leaving the remainder as a free block. Deallocation automatically merges adjacent free blocks to prevent fragmentation. The compaction feature reorganizes memory by moving all allocated blocks to lower addresses and consolidating all free space into a single contiguous block at the end. This design demonstrates key concepts in memory management including dynamic allocation, fragmentation handling, and memory compaction strategies commonly used in operating systems.

## Project Information

- **Course**: COMP 304 - Operating Systems
- **Group**: kaan-cem
- **Student**: cemguven (ID: 75957)
