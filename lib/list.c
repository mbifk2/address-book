/*
 * This code file implements a singly-linked list of nodes
 * that store address data.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

struct Node *create_node(void *data) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    if (!node) return NULL;

    node->data = data;
    node->next = NULL;
    return node;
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

int wipe_list(struct Node **list, void (*free_func)(void *)) {
    struct Node *head = *list;
    if (head == NULL) {
        return 1;
    }

    struct Node *next;
    while (head != NULL) {
        next = head->next;
        if (free_func) free_func(head->data);
        free(head);
        head = next;
    }
    *list = NULL;
    return 0;
}

int insert_at_pos(struct Node **list, struct Node *node, int pos, void (*free_func)(void *)) {
    if (pos < 1) {
        if (free_func) free_func(node->data);
        free(node);
        return 2; //invalid position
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
        if (free_func) free_func(node->data);
        free(node);
        return 2; 
    }

    node->next = curr->next;
    curr->next = node;

    return 0;
}

int delete_at_pos(struct Node **list, int pos, void (*free_func)(void *)) {
    struct Node *head = *list;
    if (head == NULL) {
        return 1;
    }

    struct Node *temp = head;

    if (pos == 1) {
        *list = head->next;
        if (free_func) free_func(head->data);
        free(head);
        return 0;
    }

    struct Node *prev = NULL;
    for (int i = 1; i < pos && temp != NULL; i++) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        return 2;
    }

    prev->next = temp->next;
    if (free_func) free_func(temp->data);
    free(temp);

    return 0;
}

struct Node *find_by_pos(struct Node **list, int pos) {
    if (*list == NULL) {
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

// struct Node *partial_find_by_field(struct Node *list, const char *q) {
//     struct Node *m = NULL;
//     struct Node *tail = NULL;

//     while (list != NULL) {
//         if ((list->name    && strstr(list->name, q)) ||
//         (list->surname && strstr(list->surname, q)) ||
//         (list->email   && strstr(list->email, q)) ||
//         (list->phone   && strstr(list->phone, q))) {
//             struct Node *c = create_node(list->name, list->surname, list->email, list->phone);

//             if (c) {
//                 if (m == NULL) {
//                     m = tail = c;
//                 } else {
//                     tail->next = c;
//                     tail = c;
//                 }
//             }
//         }
//         list = list->next;
//     }
//     return m;
// }

// struct Node *find_by_spec(struct Node *list, const char *q, int f_id) {
//     struct Node *m = NULL;
//     struct Node *tail = NULL;

//     while (list != NULL) {
//         char *f = NULL;

//         switch (f_id) {
//             case 1: f = list->name; break;
//             case 2: f = list->surname; break;
//             case 3: f = list->email; break;
//             case 4: f = list->phone; break;
//             default: return NULL;
//         }

//         if (f && strstr(f, q)) {
//             struct Node *c = create_node(list->name, list->surname, list->email, list->phone);

//             if (c) {
//                 if (m == NULL) {
//                     m = tail = c;
//                 } else {
//                     tail->next = c;
//                     tail = c;
//                 }
//             }
//         }
//         list = list->next;
//     }
//     return m;
// }
