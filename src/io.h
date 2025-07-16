/*
 * This is the header file for I/O file operations in the address book project.
*/

struct Record {
    char *name;
    char *surname;
    char *email;
    char *phone;
};

void free_data(void *data);
struct Record *parse_record(char *line);
struct Record *create_record(const char *name, const char *surname, const char *email, const char *phone);
void load_data(struct Node **list);
struct Node *partial_find_by_field(struct Node *list, const char *q);
struct Node *find_by_spec(struct Node *list, const char *q, int f_id);
void print_single_node(struct Node *node);
void print_list(struct Node *list);