/*
 * This code file is the main entry point for the address book project.
*/

#include <stdio.h>
#include "list.h"
#include "menu.h"

int main(void)
{
    struct Node *list = NULL;
    menu(&list);
    return 0;
}