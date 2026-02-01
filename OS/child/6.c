#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Listing files using execl():\n");

    execl("/bin/ls", "ls", "-l", NULL);

    printf("This will not print unless execl fails.\n");
    return 0;
}
