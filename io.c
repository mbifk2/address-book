#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#define FILENAME "/addresses.csv"

void load_data(struct Node **list) {
    char *home = getenv("HOME");
    const char *path = strcat(home, FILENAME);

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("File not found\n");
        return;
    }

    char line[128];
    while (fgets(line, sizeof(line), file)) {
        struct Node *node = NULL;
        if (strcmp(line, "\n") == 0) {
            continue; // skip empty lines
        }
        node = create_record(line);
        if (node != NULL) {
            fill_list(list, node);
        }
    }

}

