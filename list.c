#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#define SEPARATOR ","

/*
 * This code file implements a singly-linked list of nodes
 * that store record data.
*/


struct Node *create_record(char *line) {
    struct Node *new_node = NULL;
    char *name;
    char *surname;
    char *email;
    char *phone;

    name = strtok(line, SEPARATOR);
    surname = strtok(NULL, SEPARATOR);
    email = strtok(NULL, SEPARATOR);
    phone = strtok(NULL, SEPARATOR);

    new_node = create_node(name, surname, email, phone);

    return new_node;
}

struct Node *create_node(char *name, char *surname, char *email, char *phone) {
    struct Node *new_node = NULL;
    new_node = (struct Node *) malloc(sizeof(struct Node));
    if (new_node == NULL) {
        return NULL;
    }
    strcpy(new_node->name, name);
    strcpy(new_node->surname, surname);
    strcpy(new_node->email, email);
    strcpy(new_node->phone, phone);
    new_node->next = NULL;
    return new_node;
}

int add_last(struct Node **list, struct Node *node) {
    if (node == NULL)
        return 1;

    struct Node *head = *list;
    if (head == NULL) {
        *list = node;
        return 0;
    } else {
        struct Node *tail = head;
        while (tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = node;

        return 0;
    }
}

void wipe_list(struct Node **list) {
    struct Node *head = *list;
    struct Node *next;
    while (head != NULL) {
        next = head->next;
        free(head);
        head = next;
    }
    *list = NULL;
}

int insert_at_pos(struct Node **list, struct Node *node, int pos) {
    if (pos < 1) {
        fprintf(stderr, "Invalid position provided.\n");
        return 1;
    }

    if (pos == 1) {
        node->next = *list;
        *list = node;
        return 0;
    }

    struct Node *curr = *list;
    for (int i = 1; i < pos - 1 && curr != NULL; i++) {
        curr = curr->next;
    }

    if (curr == NULL) {
        fprintf(stderr, "Position is out of bounds.\n");
        return 1;
    }

    node->next = curr->next;
    curr->next = node;
    return 0;
}

void delete_at_pos(struct Node **list, int pos) {
    struct Node *head = *list;
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    struct Node *temp = head;

    if (pos == 1) {
        head = head->next;
        free(temp);
        return;
    }

    struct Node *prev = NULL;
    for (int i = 1; i < pos && temp != NULL; i++) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Out of bounds\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
}

void print_list(struct Node *list) {
    struct Node *head = list;
    int i = 1;
    while (head != NULL) {
        printf("\t%d.\t %s\t | %s\t | %s\t | %s \n", i, head->name, head->surname, head->email, head->phone);
            head = head->next;
            i++;
    }
}
