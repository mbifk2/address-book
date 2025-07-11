#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#include "io.h"

void menu (struct Node **head) {
    int choice;
    while (1) {
        printf("Address book\n");
        printf("1. Print address book\n");
        printf("Enter number of choice:\n");
        scanf("%d", &choice);
        getchar();

        if (choice == 1)
        {
            load_data(head);
            print_list(*head);
            wipe_list(head);
            getchar();
            system("clear");
            //wipe_list(head);
        }

    }
}