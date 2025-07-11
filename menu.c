#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "list.h"
#include "io.h"

#define BUFFER_SIZE 128
#define NAME_MAX 20
#define SURNAME_MAX 20
#define EMAIL_MAX 40
#define PHONE_MAX 15

void menu (struct Node **list) {
    int choice;
    int ch;
    int pos;

    char buf[BUFFER_SIZE];
    char name[NAME_MAX];
    char surname[SURNAME_MAX];
    char email[EMAIL_MAX];
    char phone[PHONE_MAX];

    load_data(list);
    if (*list != NULL) {
        printf("List loaded\n");
    } else {
        printf("Starting empty\n");
    }
    while (1) {
        printf("---------------------------------------\n");
        printf("Address book\n");
        printf("1. Print full address book\n");
        printf("2. Add new address to the book\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();
        system("clear");

        if (choice == 1) {
            //load_data(list);
            printf("All entries:\n");
            print_list(*list);
            //wipe_list(list);
            printf("Press any key to continue...\n");
            getchar();
            system("clear");            
        } else if (choice == 2 || choice == 3) {

            printf("Enter name: ");
            if (fgets(buf, BUFFER_SIZE, stdin)) {
                strtok(buf, "\n");
                strncpy(name, buf, NAME_MAX);
                name[NAME_MAX - 1] = '\0';
            }

            printf("Enter surname: ");
            if (fgets(buf, BUFFER_SIZE, stdin)) {
                strtok(buf, "\n");
                strncpy(surname, buf, SURNAME_MAX);
                surname[SURNAME_MAX - 1] = '\0';
            }

            printf("Enter email: ");
            if (fgets(buf, BUFFER_SIZE, stdin)) {
                strtok(buf, "\n");
                strncpy(email, buf, EMAIL_MAX);
                email[EMAIL_MAX - 1] = '\0';
            }

            printf("Enter phone number: ");
            if (fgets(buf, BUFFER_SIZE, stdin)) {
                strtok(buf, "\n");
                strncpy(phone, buf, PHONE_MAX);
                phone[PHONE_MAX - 1] = '\0';
            }

            struct Node *new_rec = create_node(name, surname, email, phone);
            

            printf("---------------------------------------\n");
            printf("Select where to insert the new address:\n");
            printf("1 - At the end of the book\n");
            printf("2 - At a selected position\n");
            scanf("%d", &ch);
            getchar();
            system("clear");
            
            if (ch == 1) {
               if (add_last(list, new_rec) == 0) 
                   printf("Entry added. Press any key to continue.\n");

               getchar();
               system("clear");
            } else if (ch == 2) {
                printf("Enter position: ");
                scanf("%d", &pos);
                if (insert_at_pos(list, new_rec, pos) == 0)
                    printf("Entry added. Press any key to continue.\n");

                getchar();
                system("clear");
            }
        }

    }
}