#include <stdio.h>
#include <unistd.h>

int main() {
    printf("helloworld\n");

    // Replace p1 with program p2
    execl("./p2", "p2", NULL);

    printf("If execl() works, this line will NOT run!\n");
    return 0;
}
