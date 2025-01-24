#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>


typedef struct Block {
    int start;
    int size;
    int is_free; // 1 if free, 0 if allocated
    char pid[10]; // Process ID, empty if free
    struct Block *next;
} Block;

Block *head = NULL; // Head of the memory block list

void InitializeMemory(int size) {
    head = (Block *)malloc(sizeof(Block));
    head->start = 0;
    head->size = size;
    head->is_free = 1;
    strcpy(head->pid, "");
    head->next = NULL;
    printf("HOLE INITIALIZED AT ADDRESS %d WITH %d BYTES\n", head->start, head->size);
}


void Allocate(char* PID, int size, char *type){

/* TODO*/
    Block *current = head;
    Block *best_fit = NULL;
    Block *worst_fit = NULL;
    Block *first_fit = NULL;

    while (current) {
        if (current->is_free && current->size >= size) {
            if (!first_fit) first_fit = current;
            if (!best_fit || current->size < best_fit->size) best_fit = current;
            if (!worst_fit || current->size > worst_fit->size) worst_fit = current;
        }
        current = current->next;
    }

    Block *chosen = NULL;
    if (strcmp(type, "F") == 0) {
        chosen = first_fit;
    } else if (strcmp(type, "B") == 0) {
        chosen = best_fit;
    } else if (strcmp(type, "W") == 0) {
        chosen = worst_fit;
    }

    if (chosen) {
        if (chosen->size > size) {
            Block *new_block = (Block *)malloc(sizeof(Block));
            new_block->start = chosen->start + size;
            new_block->size = chosen->size - size;
            new_block->is_free = 1;
            strcpy(new_block->pid, "");
            new_block->next = chosen->next;
            chosen->next = new_block;
        }
        chosen->size = size;
        chosen->is_free = 0;
        strcpy(chosen->pid, PID);
        printf("ALLOCATED %d BYTES TO PROCESS %s\n", size, PID);
    } else {
        printf("ERROR: Not enough memory to allocate %d bytes for process %s\n", size, PID);
    }
/*
Allocates memory from a hole to a process based on the algorithm chosen.
Type = 'F' for first fit, 'B' for best fit, 'W' for worst fit.
*/
}


void Deallocate(char* PID){

/* TODO*/
    Block *current = head;
    while (current) {
        if (!current->is_free && strcmp(current->pid, PID) == 0) {
            current->is_free = 1;
            strcpy(current->pid, "");
            printf("DEALLOCATED MEMORY FOR PROCESS %s\n", PID);

            // Merge adjacent free blocks
            if (current->next && current->next->is_free) {
                current->size += current->next->size;
                Block *temp = current->next;
                current->next = temp->next;
                free(temp);
            }
            return;
        }
        current = current->next;
    }
    printf("ERROR: Process %s not found\n", PID);
/*
Deallocates memory from a process to a hole.
If the hole is adjacent to another hole, the hole is merged with it.
*/
}


void Status(){

/* TODO*/
    Block *current = head;
    while (current) {
        if (current->is_free) {
            printf("Addresses [%d:%d] Unused\n", current->start, current->start + current->size - 1);
        } else {
            printf("Addresses [%d:%d] Process %s\n", current->start, current->start + current->size - 1, current->pid);
        }
        current = current->next;
    }
/*
Prints the status of the memory manager.
Includes each hole / process address, the amount of free memory, and the amount of allocated memory.
*/
}


void Compact(){

/* TODO*/
    int free_memory = 0;
    Block *current = head;
    Block *last_allocated = NULL;

    while (current) {
        if (current->is_free) {
            free_memory += current->size;
        } else {
            if (last_allocated) {
                last_allocated->next = current;
                current->start = last_allocated->start + last_allocated->size;
            } else {
                head = current;
                current->start = 0;
            }
            last_allocated = current;
        }
        current = current->next;
    }

    if (last_allocated) {
        last_allocated->next = NULL;
    }

    if (free_memory > 0) {
        Block *new_hole = (Block *)malloc(sizeof(Block));
        new_hole->start = last_allocated ? last_allocated->start + last_allocated->size : 0;
        new_hole->size = free_memory;
        new_hole->is_free = 1;
        strcpy(new_hole->pid, "");
        new_hole->next = NULL;

        if (last_allocated) {
            last_allocated->next = new_hole;
        } else {
            head = new_hole;
        }
    }

    printf("MEMORY COMPACTED\n");
/*
Compacts the memory manager by shifting all current processes addresses to the top and combining all holes into one larger hole.
*/
}


void printError(char *error){

/* TODO*/
    fprintf(stderr, "%s\n", error);
/*
Prints an error message to the screen.
*/
}




int main(int argc, char *argv[]) {
	
	/* TODO: fill the line below with your names and ids */
	printf(" Group Name: kaan-cem  \n Student(s) Name: cemguven \n Student(s) ID: 75957");
    
    // initialize first hole
    if(argc == 2) {
        
		/* TODO */
        int size = atoi(argv[1]);
        if (size > 0) {
            InitializeMemory(size);
        } else {
            printError("ERROR: Memory size must be a positive integer.");
            return 1;
        }
        
		//printf("HOLE INITIALIZED AT ADDRESS %d WITH %d BYTES\n",/* TODO*/, /* TODO*/);
    }
    else {
        printError("ERROR Invalid number of arguments.\n");
        return 1;
    }
    
    while(1){
        char *input = malloc(sizeof(char) * 100);
        printf("allocator>");
        fgets(input, 100, stdin);
        input[strcspn(input, "\n")] = '\0'; // remove newline from input

        if(input[0] == '\0') { // empty input = do nothing 
            continue;
        }


        char* arguments[3];
        char* token = strtok(input, " ");
        int tokenCount = 0;

        // get all arguments from input
        while(token != NULL){
            arguments[tokenCount] = token;
            token = strtok(NULL, " ");
            tokenCount++;
        }
        
        // RQ (Require Memory / Allocate): Needs 4 arguments and must check if they are valid arguments
        if(strcmp(arguments[0], "rq") == 0){
            if(  /* TODO */  tokenCount == 4){
                Allocate(  /* TODO*/ arguments[1], atoi(arguments[2]), arguments[3]);
            }
            else{
                printError("ERROR Expected expression: RQ \"PID\" \"Bytes\" \"Algorithm\".");
            }
        }
        // RL (Release Memory / Deallocate): Needs 2 arguments and must check if they are valid arguments
        else if(strcmp(arguments[0], "rl") == 0){
            if(  /* TODO */  tokenCount == 2){
                Deallocate(  /* TODO */ arguments[1]);
            }
            else{
                printError("ERROR Expected expression: RL \"PID\".");
            }
        }
        // STATUS: Needs 1 argument
        else if(strcmp(arguments[0], "status") == 0){
            if(  /* TODO*/  tokenCount == 1){
                Status();
            }
            else{
                printError("ERROR Expected expression: STATUS.");
            }
        }
        // C (Compact): Needs 1 argument
        else if(strcmp(arguments[0], "c") == 0){
            if(  /* TODO*/  tokenCount == 1){
				
                /* TODO*/
                Compact();
			}
            else{
                printError("ERROR Expected expression: C.");
            }
        }
        // EXIT: Needs 1 argument
        else if(strcmp(arguments[0], "exit") == 0){
            if(tokenCount == 1){
                printf("Exiting program.\n");
                exit(0);
            }
            else{
                printError("ERROR Expected expression: EXIT.");
            }
        }
        // If command is not recognized, print error message and continue
        else{
            printError("ERROR Invalid command.");
        }
    }
}

