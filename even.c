#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>

void handle_sighup(int bucket){
    const char *message = "Ouch!\n";
    write(STDOUT_FILENO, message, sizeof(message) - 2);
    return;
}

void handle_sigint(int bucket){
    const char *message = "Yeah!\n";
    write(STDOUT_FILENO, message, sizeof(message) - 2);
    return;
}

int main(int argc, char *argv[]) {

    //signals
    signal(SIGHUP, handle_sighup);
    signal(SIGINT, handle_sigint);

    //variables
    int i;
    int currentNum = 0;
    int n = atoi(argv[1]);

    //output
    for (i = 0; i < n; i++){
        // sleep(5);
        printf("%d\n", currentNum);
        currentNum = currentNum + 2;
        sleep(5);
    }

    return 0;
}