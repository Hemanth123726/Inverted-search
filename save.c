#include"inverted_Search.h"

int save_database( Wlist *head[])
{
    char file_name[FNAME_SIZE];

    //prompt the user to enter the file name 
    printf("Enter the filename\n");
    scanf("%s" ,file_name);

    //open the file 
    FILE *fptr = fopen(file_name , "w");
    if (fptr == NULL) {
    printf("Error: Could not open file %s for writing\n", file_name);
    return FAILURE;
    }
    for(int i = 0; i < 27  ; i++)
    {
        if(head[i] != NULL)
        {
            write_databasefile(head[i], &fptr);
        }
    }
    fclose(fptr); // Close the file after writing
    printf("Database successfully saved to %s\n", file_name);
    return SUCCESS;
}

void write_databasefile(Wlist *head, FILE** databasefile)
{
    
     while (head != NULL)
    {
        fprintf(*databasefile, "#%d;%s:%d:", tolower(head->word[0]) % 97, head->word, head->file_count);
        
        Ltable *Thead = head->Tlink;
        while (Thead != NULL)
        {
            fprintf(*databasefile, "%s;%d;", Thead->file_name, Thead->word_count);
            Thead = Thead->table_link;
        }
        fprintf(*databasefile, "\n"); // Newline for each word entry
        head = head->link;
    }
}