/*
 * This code file implements the TUI for the address book project.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#include "io.h"

#define BUFFER_SIZE 128
#define NAME_MAX 20
#define SURNAME_MAX 20
#define EMAIL_MAX 40
#define PHONE_MAX 15

#define CLS() {printf("Press any key to continue...\n"); getchar(); system("clear");}

void menu (struct Node **list) {
    int choice;
    int ch;
    int pos;
    int del;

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
        printf("2. Add a new address to the book\n");
        printf("3. Delete address(-es)\n");
        printf("4. Find an address\n");
        printf("5. Quit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        CLS();

        if (choice == 1) {
            //load_data(list);
            printf("All entries:\n");
            print_list(*list);
            //wipe_list(list);
            CLS();       
        } else if (choice == 2) {
            printf("---------------------------------------\n");
            printf("Add a new address\n");           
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
            CLS(); 
            
            if (ch == 1) {
                add_last(list, new_rec);

                CLS();
            } else if (ch == 2) {
                printf("Enter position: ");
                scanf("%d", &pos);
                CLS();
                insert_at_pos(list, new_rec, pos);

                CLS();
            }
        } else if (choice == 3) {
            printf("---------------------------------------\n");
            printf("Select what to delete:\n");
            printf("1 - A single entry by position\n");
            printf("2 - All entries in the address book\n");
            printf("Enter your choice: ");
            scanf("%d", &ch);
            CLS();

            if (ch == 1) {
                printf("---------------------------------------\n");
                printf("Delete an address by position\n");
                printf("\nEnter position: ");
                scanf("%d", &pos);
                CLS();
                delete_at_pos(list, pos);

                CLS();
            } else if (ch == 2) {
                printf("---------------------------------------\n");
                printf("Delete entire list?\n");
                printf("1 - Yes\n2 - No\n");
                printf("Enter your choice: ");
                scanf("%d", &del);
                //CLS();
                if (del == 1)
                    wipe_list(list);
                    getchar();

                CLS();

            }
        } else if (choice == 4)
        {
            printf("---------------------------------------\n");
            printf("Find an address\n");
            printf("1 - By position\n");
            printf("2 - By name, surname, email or phone number\n");
            scanf("%d", &ch);
            CLS();
            if (ch == 1) {
                printf("Enter position: ");
                scanf("%d", &pos);
                CLS();
                
                struct Node *found = find_by_pos(list, pos);
                if (found != NULL) {
                    printf("Found node at position %d:\n", pos);
                    print_single_node(found);
                    CLS();
                } else {
                    printf("List has no node at position %d\n", pos);
                    CLS();  
                }

            }

        } else if (choice == 5) {
            printf("Clearing list...\n");
            wipe_list(list);
            exit(0);
        }

    }
}