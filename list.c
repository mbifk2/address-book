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

void fill_list(struct Node **list, struct Node *node) {
    struct Node *head = *list;
    if (head == NULL) {
        *list = node;
        return;
    }

    while (head->next !=NULL) {
        head = head->next;
    }
    head->next = node;
}

void add_last(struct Node **list, struct Node *node) {
    struct Node *head = *list;
    if (head == NULL) {
        *list = node;
        return;
    } else {
        struct Node *tail = head;
        while (tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = node;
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

struct Node* delete_at_pos(struct Node **list, int pos) {
    struct Node *head = *list;
    if (head == NULL) {
        printf("List is empty\n");
        return head;
    }

    struct Node *temp = head;

    if (pos == 1) {
        head = head->next;
        free(temp);
        return head;
    }

    struct Node *prev = NULL;
    for (int i = 1; i < pos && temp != NULL; i++) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Out of bounds\n");
        return head;
    }

    prev->next = temp->next;
    free(temp);

    return head;
}

void print_list(struct Node *list) {
    struct Node *head = list;
    int i = 1;
    while (head != NULL) {
        printf("| %d. %s | %s | %s | %s |", i, head->name, head->surname, head->email, head->phone);
            head = head->next;
            i++;
    }
}
