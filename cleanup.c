#include "inverted_Search.h"

void cleanup_flist(Flist **f_head) {
    Flist *current = *f_head;
    while (current != NULL) {
        Flist *temp = current;
        current = current->link;
        free(temp);
    }
    *f_head = NULL;
}

void cleanup_database(Wlist *head[]) {
    for (int i = 0; i < 27; i++) {
        Wlist *current = head[i];
        while (current != NULL) {
            Wlist *temp_w = current;
            Ltable *current_lt = current->Tlink;
            while (current_lt != NULL) {
                Ltable *temp_lt = current_lt;
                current_lt = current_lt->table_link;
                free(temp_lt);
            }
            current = current->link;
            free(temp_w);
        }
        head[i] = NULL;
    }
}