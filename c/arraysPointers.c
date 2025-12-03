// #include <stdio.h>
// int main() {
//     int myarray[10] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
//     int i;

//     for (i=0; i <10; i++) {
//         printf("Array value %d is %d\n", i, myarray[i]);
//     }
// }



// #include <stdio.h>
// int main() {
//     int myarray[10] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
//     int i;

//     for (i=0; i <10; i++) {
//         printf("Array value %d is %d\n", i, *(myarray + i));
//     }
// }

// | Array indexing (`myarray[i]`) | Pointer arithmetic (`*(myarray + i)`)  |
// | ----------------------------- | -------------------------------------- |
// | Convenient, readable          | Shows pointer relationship explicitly  |
// | Compiler handles pointer math | Programmer handles pointer math        |
// | Most commonly used            | Useful for understanding memory layout |



/** Exercise 1
Exercise 1
Modify either of the above programs to try print values beyond the array bounds - e.g. myarr[10], myarr[11] ,etc.
Some distributions of the gcc compiler have what is called “stack protection” turned on by default. 
This causes some overflow protections to be built into progams at compile time even if they are not included by the programmer. 
To be able to demonstrate overflow vulnerabilities such as here, we need to turn off this feature by adding an option when running gcc.
This is: -fno-stack-protector For example: gcc -fno-stack-protector arrayoverflow.c -o arrayoverflow
What happens when you modify either of the above programs to try print values beyond the array bounds?
*/

#include <stdio.h>

int main() {
    int myarray[10] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
    int i;

    // Exercise 1: Accessing array normally
    for (i = 0; i < 10; i++) {
        printf("Array value %d is %d\n", i, *(myarray + i));
    }

    // Exercise 1: Accessing beyond array bounds
    // WARNING: This is undefined behavior and may crash or print garbage
    // Normally myarray[10] and myarray[11] do not exist
    printf("\nAccessing beyond array bounds (undefined behavior):\n");
    printf("myarray[10] = %d\n", *(myarray + 10)); // may print garbage
    printf("myarray[11] = %d\n", *(myarray + 11)); // may print garbage

    // If using gcc with stack protection, these may be blocked.
    // To disable: gcc -fno-stack-protector arrayoverflow.c -o arrayoverflow

    // Exercise 2: Printing memory addresses of each array element
    printf("\nMemory addresses of array elements:\n");
    for (i = 0; i < 10; i++) {
        // %p prints a pointer address, casting to void* is standard
        printf("Address of myarray[%d] = %p\n", i, (void*)(myarray + i));
    }

    // Pointer arithmetic explanation:
    // *(myarray + i) moves the pointer forward by i * sizeof(int) bytes
    // Casting to char* would allow moving by single bytes:
    // e.g. (char*)myarray + 1 moves forward 1 byte instead of 4 (on 32-bit int)

    return 0;
}
