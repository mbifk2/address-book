/*
 * This code file implements a singly-linked list of nodes
 * that store address data.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#define SEPARATOR ","

void free_node(struct Node *node) {
    free(node->name);
    free(node->surname);
    free(node->email);
    free(node->phone);
    free(node);
}

struct Node *create_record(char *line) {
    char *tokens[4];
    int i = 0;

    char *t = strtok(line, SEPARATOR);
    while (t != NULL && i < 4) {
        if (strlen(t) == 0) {
            fprintf(stderr, "Skipped line with empty field.\n");
            return NULL;
        }
        tokens[i++] = t;
        t = strtok(NULL, SEPARATOR);
    }

    if (i != 4 || strtok(NULL,SEPARATOR) != NULL) {
        fprintf(stderr, "Skipped incorrectly formed line.\n");
        return NULL;
    }

    return create_node(tokens[0], tokens[1], tokens[2], tokens[3]);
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
        free_node(new_node);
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
        free_node(head);
        head = next;
    }
    *list = NULL;
    printf("List wiped.\n");
}

void insert_at_pos(struct Node **list, struct Node *node, int pos) {
    if (pos < 1) {
        fprintf(stderr, "Invalid position provided.\n");
        free_node(node);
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
        free_node(node);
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
        *list = head->next;
        free_node(head);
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
    free_node(temp);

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
