/*
 * This is the header file for the implementation of a singly-linked list.
*/

#ifndef LIST_H
#define LIST_H

struct Node {
    void *data;
    struct Node *next;
};

struct Node *create_node(void *data);
int add_last(struct Node **list, struct Node *node);
int wipe_list(struct Node **list, void (*free_func)(void *));
int insert_at_pos(struct Node **list, struct Node *node, int pos, void (*free_func)(void *));
int delete_at_pos(struct Node **list, int pos, void (*free_func)(void *));
struct Node *find_by_pos(struct Node **list, int pos);

#endif