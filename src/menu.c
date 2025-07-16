/*
 * This code file implements the TUI for the address book project.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include "list.h"
#include "io.h"

void cont_cls()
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


int pr_int(const char *prt, int min, int max) {
    while (1) {
        char *ipt = r_line(prt);

        if (!ipt) {
            continue;
        }

        int val = atoi(ipt);
        free(ipt);

        if (val >= min && val <= max) {
            return val;
        }

        printf("Invalid input. Enter a number between %d and %d.\n", min, max);
    }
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
        choice = pr_int("Enter choice: ", 1, 5);

        system("clear");

        if (choice == 1)
        {
            if (*list != NULL) {
                printf ("All entries: \n");
                print_list(*list);
            } else {
                printf("List is empty.\n");
            }

            cont_cls();
        }
        else if (choice == 2)
        {
            printf("---------------------------------------\n");
            printf("Add a new address\n");

            name =  r_line("Enter name: ");
            surname = r_line("Enter surname: ");
            email = r_line("Enter email: ");
            phone = r_line("Enter phone number: ");   
            
            struct Record *r = create_record(name, surname, email, phone);

            if (name && surname && email && phone)
            {
                struct Node *new_rec = create_node(r);

                printf("---------------------------------------\n");
                printf("Select where to insert the new address:\n");
                printf("1 - At the end of the book\n");
                printf("2 - At a selected position\n");
                printf("3 - Back\n");
                ch = pr_int("Enter choice: ", 1, 3);
                system("clear");

                if (ch == 1)
                {
                    if (add_last(list, new_rec) == 0) printf("Added.\n"); 
                    else printf("Failed to add address.\n");
                    
                    cont_cls();
                }
                else if (ch == 2)
                {
                    printf("---------------------------------------\n");
                    printf("Insert an address by position\n");
                    pos = pr_int("Enter position: ", 1, __INT32_MAX__);
                    if (insert_at_pos(list, new_rec, pos, free_data) == 0) printf("Added address with name %s at position %d.\n", name, pos);

                    else fprintf(stderr, "Provided position is out of bounds.\n");
                    cont_cls();
                }
                else if (ch == 3) {
                    free(name);
                    free(surname);
                    free(email);
                    free(phone);
                    free_data(r); 
                    free(new_rec);
                    continue;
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
            printf("3 - Back\n");
            ch = pr_int("Enter choice: ", 1, 3);
            system("clear");

            if (ch == 1)
            {
                printf("---------------------------------------\n");
                printf("Delete an address by position\n");
                pos = pr_int("Enter position: ", 1, __INT32_MAX__);
                int s = delete_at_pos(list, pos, free_data);
                if (s == 0) printf("Deleted address at position %d.\n", pos);
                else if (s == 1) printf("List is empty.\n");
                else if (s == 2) fprintf(stderr, "Provided position is out of bounds.\n");

                cont_cls();
            }
            else if (ch == 2)
            {
                printf("---------------------------------------\n");
                printf("Delete entire list?\n");
                printf("1 - Yes\n2 - No\n");
                del = pr_int("Enter your choice: ", 1, 2);
                if (del == 1) {
                    if (wipe_list(list, free_data) == 0) printf("List wiped.\n");
                    else printf("List is already empty.\n");
                }

                cont_cls();
            }
            else if (ch == 3) {
                continue;
            }
        }
        else if (choice == 4)
        {
            printf("---------------------------------------\n");
            printf("Find an address\n");
            printf("1 - By position\n");
            printf("2 - General find by all fields\n");
            printf("3 - Find by specific field\n");
            printf("4 - Back\n");
            ch = pr_int("Enter choice: ", 1, 4);
            system("clear");

            if (ch == 1)
            {
                printf("---------------------------------------\n");
                printf("Find address by position\n");
                pos = pr_int("Enter position: ", 1, __INT32_MAX__);                
                struct Node *found = find_by_pos(list, pos);

                if (found != NULL)
                {
                    printf("Found node at position %d:\n", pos);
                    print_single_node(found);
                    cont_cls();
                }
                else
                {
                    printf("List has no node at position %d\n", pos);
                    cont_cls();
                }
            }
            else if (ch == 2)
            {
                printf("---------------------------------------\n");
                printf("Search all address fields\n");
                q = r_line("Enter name, surname, email or phone number: ");
                m = partial_find_by_field(*list, q);

                if (m != NULL) {
                    printf("Found matches:\n");
                    print_list(m);
                    cont_cls();
                } else {
                    printf("No matches found.\n");
                    cont_cls();
                }
                wipe_list(&m, free_data);
                free(q);

            }
            else if (ch == 3) {
                printf("---------------------------------------\n");
                printf("Find address by specific field\n");
                printf("1 - Name\n");
                printf("2 - Surname\n");
                printf("3 - Email address\n");
                printf("4 - Phone number\n");
                printf("5 - Back\n");
                f_id = pr_int("Enter choice: ", 1, 5);

                if (f_id == 5) {
                    continue;
                }
                
                q = r_line("Enter search term: ");
                m = find_by_spec(*list, q, f_id);
                if (m != NULL) {
                    printf("Found matches:\n");
                    print_list(m);
                    cont_cls();
                } else {
                    printf("No matches found.\n");
                    cont_cls();
                }
                wipe_list(&m, free_data);
                free(q);
            }
            else if (ch == 4) {
                continue;
            }
        } 
        else if (choice == 5)
        {
            printf("Clearing list...\n");
            wipe_list(list, free_data);
            printf("Done.\n");
            exit(0);
        }
    }
}