// ####### 2.7 Overflows, Assignments, and Other Trouble ################//

/**
Adding 2 to the unsigned char c, which holds a value of 255 as shown above, results in the value of c
wrapping. The end result is that c has a value of 1.
*/
// #include <stdio.h>

// int main() {
//     unsigned char c;
//     c = 255;
//     c += 2;
//     printf("c = %u\n", c); // use %u for unsigned integer
//     return 0;
// }

/**
The least significant 16 bits of the 32-bit int i are copied into the 16-bit short s. Unfortunately as a
16-bit signed number, 32769 becomes -32767 which is then the new value of s.
*/

// #include <stdio.h>

// int main() {
//     int i;
//     short s;
//     i = 32769;
//     s = i;
//     printf("i = %d\n", i);
//     printf("s = %d\n", s);
//     return 0;
// }

/**
The integer i is copied to the float f. The compiler does the right thing, and adds code to convert from integer
representation to floating point representation, but this value is too large to be held in a 32-bit float without
losing precision. f ends up holding the value 1234567936.000000. Using a double here would have
13 avoided this particular rounding error. */

// #include <stdio.h>

// int main() {
//     int i;
//     float f;
//     i = 1234567890;
//     f = i;
//     printf("i = %d\n", i);
//     printf("f = %.0f\n", f);   // print float with no decimals
//     return 0;
// }

/** 
This is an arithmetic error. In Java, this would throw an exception. In C, it causes the process to crash, and
to dump a core file:
*/
// #include <stdio.h>

// int main() {
//     int i = 1;
//     int j = 0;
//     int k;

//     printf("About to divide i (%d) by j (%d)...\n", i, j);

//     // This will cause undefined behavior (likely a runtime crash)
//     k = i / j;

//     // This line will probably never be reached
//     printf("k = %d\n", k);

//     return 0;
// }

/**
The CPU raised a divide-by-zero exception, which the operating system trapped, and aborted execution of
your program. There’s no indication as to what exactly you did wrong, or where in your program the error
is. But be grateful - if the OS hadn’t handled this, the system would have crashed - it did the best it could,
and preserved the evidence. Your best hope now is to use a debugger such as gdb to examine that core file.
Note the use of the -g flag above - without this the executable will not include debugging symbols that gdb
needs.
14
*/


// ####### 2.8 Arrays ################//

/**
The statement int a[10]; declares an array of ten integers, and allocates memory on the stack for this
array. As it’s on the stack, the memory will be automatically freed when a goes out of scope.
The for loop here simply sets the values of the elements of a to be zero. You cannot expect C to zero
memory for you. Note that the first element of a is a[0] and the last element is a[9].
*/
// #include <stdio.h>

// int main() {
//     int a[10];
//     int i;

//     for (i = 0; i < 10; i++) {
//         a[i] = 0;
//     }

//     // Print the array to verify
//     for (i = 0; i < 10; i++) {
//         printf("a[%d] = %d\n", i, a[i]);
//     }

//     return 0;
// }

/**
C does not perform any array bounds checking - this makes array use in C very fast, but it also makes it a
little dangerous. A common error is to index beyond the end of an array. For example:
int x=
*/

// #include <stdio.h>

// int main() {
//     int x=0;
//     int a[10];
//     int i;
//     for (i = 0; i <= 10; i++) { 
//         a[i]=27;
//     }
//     printf("The value of x is %d\n", x);

//     // return x;
// }

// ##### 2.9 Pointers and Addresses  ##########

/**
C also gives you access to memory addresses. For example, if you want to find out the address in memory
where a variable is stored, you can do the following:
*/

// #include <stdio.h>

// int main() {
//     int x = 0;

//     printf("The address of x is %p\n", (void*)&x);

//     return 0;
// }

/**
In C, an address is itself a data type, known as a pointer. Pointers can be assigned and copied just like any
other variable, and they can be dereferenced so that the memory being pointed to can be read or written. For
example:
*/

// #include <stdio.h>

// int main() {
//     int x = 0;
//     int *p;

//     p = &x;

//     printf("The address of x is %p\n\n", (void*)p);
//     printf("The value of x is %d\n\n", *p);

//     *p = 27;   // write through the pointer

//     printf("The value of x is now %d\n", x);

//     return 0;
// }


// ##################### 2.10 Dynamic Memory Allocation ########### //

/**
The main way to dynamically allocate memory in C is to use the malloc() function, or one of a family of
closely related functions. For example:
*/

// #include <stdio.h>
// #include <stdlib.h>

// int main() {
//     int *buffer;
//     int i;

//     buffer = malloc(10 * sizeof(int));

//     if (buffer == NULL) {
//         printf("Memory allocation failed\n");
//         return 1;
//     }

//     for (i = 0; i < 10; i++) {
//         buffer[i] = i;
//     }

//     for (i = 0; i < 10; i++) {
//         printf("buffer[%d] is %d\n", i, buffer[i]);
//     }

//     free(buffer);

//     return 0;
// }


// #### 2.11 Text Strings ####//

/**
Most programming languages have support for text strings as first class types. However, most CPUs have no
special support for strings, so all this entails quite a bit of work by the compiler. C generally closely reflects
the hardware capabilities, and so C doesn’t have much in the way special support for text strings in the base
language. Thus strings in C are implemented using arrays and pointers, as shown below: 
*/

// #include <stdio.h>
// #include <stdlib.h>

// int main() {
//     char *s1;
//     char s2[80];
//     char *s3;

//     s1 = "Hello";
//     s3 = malloc(80);

//     if (s3 == NULL) {
//         printf("Memory allocation failed\n");
//         return 1;
//     }

//     printf("Enter your first name:\n");
//     fgets(s2, 80, stdin);

//     printf("Enter your last name:\n");
//     fgets(s3, 80, stdin);

//     printf("%s %s %s\n", s1, s2, s3);

//     free(s3);

//     return 0;
// }


/**
It is important to understand that a variable of type char * is only ever a pointer from the compiler’s point
of view. It’s easy to forget this. For example, if you want to compare two strings, you might incorrectly type:
*/

// #include <stdio.h>

// int main() {
//     char s1[80];
//     char s2[80];

//     printf("Enter first word:\n\n");
//     fgets(s1, 80, stdin);

//     printf("Enter second word:\n\n");
//     fgets(s2, 80, stdin);

//     // WRONG: compares memory addresses, not contents
//     if (s1 == s2) {
//         printf("Words are the same\n");
//     } else {
//         printf("Words are different\n");
//     }

//     return 0;
// }

/**
To actually compare the contents of strings, you need to use the strcmp() function from the standard
library:
*/


#include <stdio.h>
#include <string.h>

int main() {
    char s1[80];
    char s2[80];

    printf("Enter first word:\n\n");
    fgets(s1, 80, stdin);

    printf("Enter second word:\n\n");
    fgets(s2, 80, stdin);

    // Remove trailing newline from fgets
    s1[strcspn(s1, "\n")] = 0;
    s2[strcspn(s2, "\n")] = 0;

    if (strcmp(s1, s2) == 0) {
        printf("Words are the same\n");
    } else {
        printf("Words are different\n");
    }

    return 0;
}
