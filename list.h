/*
 * This is the header file for the implementation of a singly-linked list.
*/

struct Node {
    char name[20];
    char surname[20];
    char email[30];
    char phone[15];
    struct Node *next;
};

struct Node *create_record(char *line);
struct Node *create_node(char *name, char *surname, char *email, char *phone);
void add_last(struct Node **list, struct Node *node);
void wipe_list(struct Node **list);
void insert_at_pos(struct Node **list, struct Node *node, int pos);
void delete_at_pos(struct Node **list, int pos);
struct Node *find_by_pos(struct Node **list, int pos);
void print_single_node(struct Node *node);
void print_list(struct Node *list);