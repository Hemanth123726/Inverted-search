#include "inverted_Search.h"

void display_database(Wlist *head[])
{
    printf("\n%-6s %-15s %-10s %-40s\n", "[Idx]", "[Word]", "FileCnt", "FileName(s) and WordCnt");
    printf("----------------------------------------------------------------------\n");

    for (int i = 0; i < 27; i++)
    {
        if (head[i] != NULL)
        {
            print_word_count(head[i]);
        }
    }
}

int print_word_count(Wlist *head)
{
    while (head != NULL)
    {
        printf("[%-2d]  %-15s  %-5d file/s\t", tolower(head->word[0]) % 97, head->word, head->file_count);

        Ltable *Thead = head->Tlink;

        while (Thead)
        {
            printf("File: %-20s Count: %-3d\t", Thead->file_name, Thead->word_count);
            Thead = Thead->table_link;
        }

        printf("\n");
        head = head->link;
    }
    return SUCCESS;
}
