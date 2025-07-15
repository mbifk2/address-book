/*
 * This code file implements the TUI for the address book project.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include "list.h"
#include "io.h"

void cls()
{
    printf("Press any key to continue...\n");
    getchar();
    system("clear");
}

void trim_nline(char *str)
{
    if (str) {
        char *nl = strchr(str, '\n');

        if (nl)
            *nl = '\0';
    }
}

char *r_line(const char *prt)
{
    char *l = NULL;
    size_t len = 0;
    ssize_t nread;

    do {
        printf("%s", prt);
        nread = getline(&l, &len, stdin);

        if (nread == -1) {
            free(l);
            return NULL;
        }

        trim_nline(l);      
    } while (strlen(l) == 0);

    return l;
}



void menu(struct Node **list)
{
    int choice;
    int ch;
    int pos;
    int del;

    char *name;
    char *surname;
    char *email;
    char *phone;

    char *q;
    int f_id;
    struct Node *m;

    load_data(list);
    if (*list != NULL) {
        printf("List loaded\n");
    } else {
        printf("Starting empty\n");
    }
    while (1)
    {
        printf("---------------------------------------\n");
        printf("Address book\n");
        printf("1. Print full address book\n");
        printf("2. Add a new address to the book\n");
        printf("3. Delete address(-es)\n");
        printf("4. Find an address\n");
        printf("5. Quit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        cls();

        if (choice == 1)
        {
            // load_data(list);
            printf("All entries:\n");
            print_list(*list);
            // wipe_list(list);
            cls();
        }
        else if (choice == 2)
        {
            printf("---------------------------------------\n");
            printf("Add a new address\n");
            name =  r_line("Enter name: ");
            surname = r_line("Enter surname: ");
            email = r_line("Enter email: ");
            phone = r_line("Enter phone number: ");

            if (name && surname && email && phone)
            {
                struct Node *new_rec = create_node(name, surname, email, phone);

                printf("---------------------------------------\n");
                printf("Select where to insert the new address:\n");
                printf("1 - At the end of the book\n");
                printf("2 - At a selected position\n");
                scanf("%d", &ch);
                cls();

                if (ch == 1)
                {
                    add_last(list, new_rec);
                    cls();
                }
                else if (ch == 2)
                {
                    printf("Enter position: ");
                    scanf("%d", &pos);
                    cls();
                    insert_at_pos(list, new_rec, pos);

                    cls();
                }
            }

            free(name);
            free(surname);
            free(email);
            free(phone);
        }
        else if (choice == 3)
        {
            printf("---------------------------------------\n");
            printf("Select what to delete:\n");
            printf("1 - A single entry by position\n");
            printf("2 - All entries in the address book\n");
            printf("Enter your choice: ");
            scanf("%d", &ch);
            cls();

            if (ch == 1)
            {
                printf("---------------------------------------\n");
                printf("Delete an address by position\n");
                printf("\nEnter position: ");
                scanf("%d", &pos);
                cls();
                delete_at_pos(list, pos);

                cls();
            }
            else if (ch == 2)
            {
                printf("---------------------------------------\n");
                printf("Delete entire list?\n");
                printf("1 - Yes\n2 - No\n");
                printf("Enter your choice: ");
                scanf("%d", &del);
                if (del == 1)
                    wipe_list(list);
                getchar();

                cls();
            }
        }
        else if (choice == 4)
        {
            printf("---------------------------------------\n");
            printf("Find an address\n");
            printf("1 - By position\n");
            printf("2 - General find by search term\n");
            printf("3 - Find by specific field\n");
            scanf("%d", &ch);
            cls();
            if (ch == 1)
            {
                printf("---------------------------------------\n");
                printf("Find address by position\n");
                printf("Enter position: ");
                scanf("%d", &pos);
                cls();

                struct Node *found = find_by_pos(list, pos);
                if (found != NULL)
                {
                    printf("Found node at position %d:\n", pos);
                    print_single_node(found);
                    cls();
                }
                else
                {
                    printf("List has no node at position %d\n", pos);
                    cls();
                }
            }
            else if (ch == 2)
            {
                printf("---------------------------------------\n");
                printf("Find address by field\n");
                q = r_line("Enter name, surname, email or phone number: ");
                m = partial_find_by_field(*list, q);
                //cls();
                if (m != NULL) {
                    printf("Found matches:\n");
                    print_list(m);
                    cls();
                } else {
                    printf("No matches found.\n");
                    cls();
                }
                wipe_list(&m);
                free(q);

            }
            else if (ch == 3) {
                printf("---------------------------------------\n");
                printf("Search by specific field\n");
                printf("1 - Name\n");
                printf("2 - Surname\n");
                printf("3 - Email address\n");
                printf("4 - Phone number\n");
                scanf("%d", &f_id);
                cls();

                q = r_line("Enter search term: ");
                m = find_by_spec(*list, q, f_id);
                if (m != NULL) {
                    printf("Found matches:\n");
                    print_list(m);
                    cls();
                } else {
                    printf("No matches found.\n");
                    cls();
                }
                wipe_list(&m);
                free(q);
            }
        } 
        else if (choice == 5)
        {
            printf("Clearing list...\n");
            wipe_list(list);
            exit(0);
        }
    }
}