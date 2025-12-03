#include <stdio.h>
#include <string.h>

int main() {
    char dest[10];         // destination buffer of 10 bytes
    char src[] = "Hello";  // source string

    strcpy(dest, src);     // copy src into dest

    printf("dest: %s\n", dest);
    return 0;
}
