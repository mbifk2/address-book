/*
 * This is the header file for the implementation of a singly-linked list.
*/

struct Node {
    char *name;
    char *surname;
    char *email;
    char *phone;
    struct Node *next;
};

void free_node(struct Node *node);
struct Node *create_record(char *line);
struct Node *create_node(char *name, char *surname, char *email, char *phone);
int add_last(struct Node **list, struct Node *node);
int wipe_list(struct Node **list);
int insert_at_pos(struct Node **list, struct Node *node, int pos);
int delete_at_pos(struct Node **list, int pos);
struct Node *find_by_pos(struct Node **list, int pos);
struct Node *partial_find_by_field(struct Node *list, const char *q);
struct Node *find_by_spec(struct Node *list, const char *q, int f_id);