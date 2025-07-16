/*
 * This code code file implements I/O file operations for the address book project.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

#define PATH_MAX 256
#define FILENAME "addresses.csv"

void load_data(struct Node **list) {
    const char *home = getenv("HOME");
    if (!home) {
        fprintf(stderr, "HOME env variable not set\n");
        exit(1);
    }

    char path[PATH_MAX];
    snprintf(path, sizeof(path), "%s/%s", home, FILENAME);

    FILE *file = fopen(path, "r");
    if (!file) {
        fprintf(stderr, "File addresses.csv not found in user's home directory\n");
        return;
    }

    char line[128];
    while (fgets(line, sizeof(line), file)) {
        struct Node *node = NULL;
        if (strcmp(line, "\n") == 0) {
            fprintf(stderr, "Skipped empty line\n");
            continue;
        }

        node = create_record(line);
        if (node != NULL) {
            add_last(list, node);
        }
    }

    fclose(file);
}

void print_single_node (struct Node *node) {
    if (node == NULL) {
        printf("Nothing to print.\n");
        return;
    }

    printf("--------------------------------------------------------------------------------\n");
    printf("| %-20s | %-20s | %-25s | %-15s |\n", "Name", "Surname", "Email", "Phone");
    printf("--------------------------------------------------------------------------------\n");

    printf("| %-20s | %-20s | %-25s | %-15s |\n", node->name, node->surname, node->email, node->phone);
    printf("--------------------------------------------------------------------------------\n");

}

void print_list(struct Node *list) {
    struct Node *head = list;

    if (head == NULL) {
        printf("Address book is empty.\n");
        return;
    }

    printf("--------------------------------------------------------------------------------\n");
    printf("| %-3s | %-20s | %-20s | %-25s | %-15s |\n", "#", "Name", "Surname", "Email", "Phone");
    printf("--------------------------------------------------------------------------------\n");

    int i = 1;
    while (head != NULL) {
        printf("| %-3d | %-20s | %-20s | %-25s | %-15s |\n",
               i, head->name, head->surname, head->email, head->phone);
        head = head->next;
        i++;
    }

    printf("--------------------------------------------------------------------------------\n");
}

