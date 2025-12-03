/**
Have a look at Addition with Pointers from last week’s lab (C program to add two numbers using pointers) and 
also section 2.9 of the tutorial by Handley that is mentioned above.
Write a C program that implements a swap function that can be called to swap the values of two integers; 
i.e. write the two functions:

main() that declares and initialises two integers i and j and calls swap()
swap() that swaps two integers
*/

#include <stdio.h>

// Swapping
void swap(int *a, int *b) {
    int swapping = *a;  // Store value at a
    *a = *b;          // Put value at b into a
    *b = swapping;       // Put original a into b
}

int main() {
    int i = 5, j = 10;

    printf("Before swap: i = %d, j = %d\n", i, j);
    swap(&i, &j);  // pass addresses of i and j
    printf("After swap: i = %d, j = %d\n", i, j);

    return 0;
}
