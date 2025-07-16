/*
 * This code file is the main entry point for the address book project.
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include "list.h"
#include "menu.h"
#include "io.h"

struct Node *list;

void sigint(int sig) {
    write(0, "\nSIGINT received. Freeing memory...\n", 33);
    wipe_list(&list, free_data);
    exit(130);
}

void sigquit(int sig) {
    write(0, "\nSIGQUIT received. Cleaning up...\n", 35);
    wipe_list(&list, free_data);
    exit(131);
}

int main(void)
{
    signal(SIGINT, sigint);
    signal(SIGQUIT, sigquit);

    list = NULL;
    menu(&list);

    return 0;
}