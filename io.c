/*
 * This code code file implements I/O file operations for the address book project.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

#define PATH_MAX 256
#define FILENAME "addresses.csv"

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
        struct Node *node = NULL;
        if (strcmp(line, "\n") == 0) {
            fprintf(stderr, "Skipped empty line\n");
            continue;
        }

        node = create_record(line);
        if (node != NULL) {
            add_last(list, node);
        }
    }

    fclose(file);
}

