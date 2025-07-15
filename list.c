/*
 * This code file implements a singly-linked list of nodes
 * that store address data.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#define SEPARATOR ","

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

    if (!name || !surname || !email || !phone) {
        fprintf(stderr, "Skipped incorrectly formed line.\n");
        return NULL;
    }

    new_node = create_node(name, surname, email, phone);

    return new_node;
}

struct Node *create_node(char *name, char *surname, char *email, char *phone) {
    struct Node *new_node = NULL;
    new_node = (struct Node *)malloc(sizeof(struct Node));
    
    if (new_node == NULL) {
        return NULL;        
    }

    new_node->name = strdup(name);
    new_node->surname = strdup(surname);
    new_node->email = strdup(email);
    new_node->phone = strdup(phone);

    if (!new_node->name || !new_node->surname || !new_node->email || !new_node->phone) {
        free(new_node->name);
        free(new_node->surname);
        free(new_node->email);
        free(new_node->phone);
        free(new_node);
        return NULL;
    }

    new_node->next = NULL;
    return new_node;
}

void add_last(struct Node **list, struct Node *node) {
    if (node == NULL)
        fprintf(stderr, "Cannot insert an empty entry.\n");

    struct Node *head = *list;
    if (head == NULL) {
        *list = node;
        printf("New node with name %s inserted as first entry of list.\n", node->name);
        return;
    } else {
        struct Node *tail = head;
        while (tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = node;

        printf("New node with name %s added to end of list.\n", node->name);
    }
}

void wipe_list(struct Node **list) {
    struct Node *head = *list;
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node *next;
    while (head != NULL) {
        next = head->next;
        free(head->name);
        free(head->surname);
        free(head->email);
        free(head->phone);
        free(head);
        head = next;
    }
    *list = NULL;
    printf("List wiped.\n");
}

void insert_at_pos(struct Node **list, struct Node *node, int pos) {
    if (pos < 1) {
        fprintf(stderr, "Invalid position provided.\n");
        free(node->name);
        free(node->surname);
        free(node->email);
        free(node->phone);
        free(node);
        return;
    }

    if (pos == 1) {
        node->next = *list;
        *list = node;
        printf("Entry with name %s inserted as top member of list.\n",node->name);
        return;
    }

    struct Node *curr = *list;
    for (int i = 1; i < pos - 1 && curr != NULL; i++) {
        curr = curr->next;
    }

    if (curr == NULL) {
        fprintf(stderr, "Position is out of bounds.\n");
        free(node->name);
        free(node->surname);
        free(node->email);
        free(node->phone);
        free(node);
        return;
    }

    node->next = curr->next;
    curr->next = node;

    printf("Entry with name %s inserted at position %d.\n",node->name, pos);
    return;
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
        printf("Top entry deleted.\n");
        return;
    }

    struct Node *prev = NULL;
    for (int i = 1; i < pos && temp != NULL; i++) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        fprintf(stderr,"Selected position is out of bounds.\n");
        return;
    }

    prev->next = temp->next;
    free(temp->name);
    free(temp->surname);
    free(temp->email);
    free(temp->phone);
    free(temp);

    printf("Entry deleted at position %d\n", pos);
}

struct Node *find_by_pos(struct Node **list, int pos) {
    if (*list == NULL) {
        printf("List is empty.\n");
        return NULL;
    }

    struct Node *curr = *list;
    int i = 1;
    while (curr != NULL) {
        if (i == pos) {
            return curr;
        }
        i++;
        curr = curr->next;
    }

    return NULL;
}

struct Node *partial_find_by_field(struct Node *list, const char *q) {
    struct Node *m = NULL;
    struct Node *tail = NULL;

    while (list != NULL) {
        if ((list->name    && strstr(list->name, q)) ||
        (list->surname && strstr(list->surname, q)) ||
        (list->email   && strstr(list->email, q)) ||
        (list->phone   && strstr(list->phone, q))) {
            struct Node *c = create_node(list->name, list->surname, list->email, list->phone);

            if (c) {
                if (m == NULL) {
                    m = tail = c;
                } else {
                    tail->next = c;
                    tail = c;
                }
            }
        }
        list = list->next;
    }
    return m;
}

struct Node *find_by_spec(struct Node *list, const char *q, int f_id) {
    struct Node *m = NULL;
    struct Node *tail = NULL;

    while (list != NULL) {
        char *f = NULL;

        switch (f_id) {
            case 1: f = list->name; break;
            case 2: f = list->surname; break;
            case 3: f = list->email; break;
            case 4: f = list->phone; break;
            default: return NULL;
        }

        if (f && strstr(f, q)) {
            struct Node *c = create_node(list->name, list->surname, list->email, list->phone);

            if (c) {
                if (m == NULL) {
                    m = tail = c;
                } else {
                    tail->next = c;
                    tail = c;
                }
            }
        }
        list = list->next;
    }
    return m;
}

void print_single_node (struct Node *node) {
    if (node == NULL) {
        printf("Nothing to print.\n");
        return;
    }

    printf("\t %s\t | %s\t | %s\t | %s \n", node->name, node->surname, node->email, node->phone);
}

void print_list(struct Node *list) {
    struct Node *head = list;

    int i = 1;
    while (head != NULL) {
        printf("%d.\t %s\t | %s\t | %s\t | %s \n", i, head->name, head->surname, head->email, head->phone);
            head = head->next;
            i++;
    }
}
