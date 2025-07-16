/*
 * This code code file implements I/O file operations for the address book project.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#include "io.h"

#define PATH_MAX 256
#define FILENAME "addresses.csv"
#define SEPARATOR ","

void free_data(void *data) {
    if (!data) return;
    struct Record *r = (struct Record *)data;
    free(r->name);
    free(r->surname);
    free(r->email);
    free(r->phone);
    free(r);
}

char *strdup_safe(const char *s) {
    return s ? strdup(s) : NULL;
}

struct Record *copy_r(struct Record *r) {
    if (!r) return NULL;

    struct Record *cr = malloc(sizeof(struct Record));
    if (!r) return NULL;

    cr->name    = r->name    ? strdup_safe(r->name)    : "none";
    cr->surname = r->surname ? strdup_safe(r->surname) : "none";
    cr->email   = r->email   ? strdup_safe(r->email)   : "none";
    cr->phone   = r->phone   ? strdup_safe(r->phone)   : "none";

    return cr;
}

struct Record *parse_record(char *line) {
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

    return create_record(tokens[0], tokens[1], tokens[2], tokens[3]);
}

struct Record *create_record(const char *name, const char *surname, const char *email, const char *phone) {
    struct Record *rec = malloc(sizeof(struct Record));
    if (!rec) return NULL;

    rec->name = strdup_safe(name);
    rec->surname = strdup_safe(surname);
    rec->email = strdup_safe(email);
    rec->phone = strdup_safe(phone);

    if (!rec->name || !rec->surname || !rec->email || !rec->phone) {
        free_data(rec);
        return NULL;
    }

    return rec;
}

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
        struct Record *p = NULL;
        struct Node *node = NULL;
        if (strcmp(line, "\n") == 0) {
            fprintf(stderr, "Skipped empty line\n");
            continue;
        }

        p = parse_record(line);
        if (p != NULL) {
            node = create_node(p);
            add_last(list, node);
        }
    }

    fclose(file);
}

struct Node *partial_find_by_field(struct Node *list, const char *q) {
    struct Node *m = NULL;
    struct Node *tail = NULL;

    while (list != NULL) {
        struct Record *r = (struct Record *)list->data;

        if ((r->name    && strstr(r->name, q)) ||
            (r->surname && strstr(r->surname, q)) ||
            (r->email   && strstr(r->email, q)) ||
            (r->phone   && strstr(r->phone, q))) {
                struct Record *c = copy_r(r);
                struct Node *n = create_node(c);

                if (!m) m = tail = n;
                else {tail->next = n; tail = n;}

        }
        list = list->next;
    }

    return m;
}

struct Node *find_by_spec(struct Node *list, const char *q, int f_id) {
    struct Node *m = NULL;
    struct Node *tail = NULL;

    while (list != NULL) {
        struct Record *r = (struct Record *)list->data;
        char *f = 0;

        switch (f_id) {
            case 1: f = r->name; break;
            case 2: f = r->surname; break;
            case 3: f = r->email; break;
            case 4: f = r->phone; break;
            default: return NULL;
        }

        if (f && strstr(f, q)) {
            struct Record *c = copy_r(r);
            struct Node *n = create_node(c);

            if (!m) m = tail = n;
            else {tail->next = n; tail = n;}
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
    
    struct Record *r = (struct Record *)node->data;

    printf("--------------------------------------------------------------------------------\n");
    printf("| %-20s | %-20s | %-25s | %-15s |\n", "Name", "Surname", "Email", "Phone");
    printf("--------------------------------------------------------------------------------\n");

    printf("| %-20s | %-20s | %-25s | %-15s |\n", r->name, r->surname, r->email, r->phone);
    printf("--------------------------------------------------------------------------------\n");

}

void print_list(struct Node *list) {
    struct Node *head = list;
    struct Record *r = NULL;

    if (head == NULL) {
        printf("Address book is empty.\n");
        return;
    }

    printf("--------------------------------------------------------------------------------\n");
    printf("| %-3s | %-20s | %-20s | %-25s | %-15s |\n", "#", "Name", "Surname", "Email", "Phone");
    printf("--------------------------------------------------------------------------------\n");

    int i = 1;
    while (head != NULL) {
        r = (struct Record *)head->data;
        printf("| %-3d | %-20s | %-20s | %-25s | %-15s |\n",
               i, r->name, r->surname, r->email, r->phone);
        head = head->next;
        i++;
    }

    printf("--------------------------------------------------------------------------------\n");
}

