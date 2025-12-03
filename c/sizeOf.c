/**
C allows flexibility in how many bytes of memory are allocated to integer variables defined using “int” 
using the sizeof() function. Find out what the size of an int is on your system. The following code will do it:
*/

// #include <stdio.h>
// int main()
// {
//     printf("int size is %d\n", sizeof(int));
// }


#include <stdio.h>

int main() {
    printf("int size is %zu bytes\n", sizeof(int));
    // printf("char size is %zu bytes\n", sizeof(char));
    // printf("float size is %zu bytes\n", sizeof(float));
    // printf("double size is %zu bytes\n", sizeof(double));

    return 0;
}
