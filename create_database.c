#include "inverted_Search.h"
char *fname;
void create_database(Flist *f_head, Wlist *head[])
{
    //traverse through the file linked list 
    while(f_head)
    {
        read_datafile(f_head , head , f_head->file_name);
        f_head = f_head->link;
    }
}
Wlist * read_datafile(Flist *file, Wlist *head[], char *filename)
{
    fname = filename;
    int flag = 0;
    //open the file in read mode 
    FILE *fptr = fopen(filename , "r");
        if(fptr == NULL) {
        printf("Error opening file %s\n", filename);
        return NULL;
    }
      //declare an array to store the word 
    char word[WORD_SIZE];

    while(fscanf(fptr , "%s" , word) != EOF)
    {
        //find index 
        int index = tolower(word[0]) % 97;

        //other than alphabet 
        if(!(index >= 0 && index <= 25))
        {
            index = 26;
        }
        
        // check for word repeatancy 
            if(head[index] != NULL)
            {
                Wlist *temp = head[index];
                // compare each node word with new word 
                while(temp)
                {
                    if(!strcmp(temp->word , word))
                    {
                        update_word_count(&temp , filename);
                        flag = 1;
                        break;

                    }
                    temp = temp->link;
                }
            }

            if(flag == 0)
            {   
                     // called only when words are not repeated 
                insert_at_last(&head[index] , word);
            }

    }
}


int update_word_count(Wlist ** head, char * file_name)
{
   
    // check for the filenames , if same -> increment word_count
    // if filenames are different -> increment file_count , create new Ltable node

    Ltable *temp_ltable = (*head)->Tlink;
     // Start from the link table of the current word
    while (temp_ltable != NULL)
    {
        if (strcmp(temp_ltable->file_name, file_name) == 0)
        {
            // Filename found, increment word_count
            temp_ltable->word_count++;
            return SUCCESS;
        }
        temp_ltable = temp_ltable->table_link;
    }

    // If filename is not found in the existing link table, it's a new file for this word
    // Increment file_count for the word
    (*head)->file_count++;

    // Create a new Ltable node and add it to the beginning of the Tlink list for the current word
    Ltable *new_ltable = malloc(sizeof(Ltable));
    if (new_ltable == NULL)
    {
        return FAILURE; // Or appropriate error code
    }
    new_ltable->word_count = 1; // First occurrence in this new file
    strcpy(new_ltable->file_name, file_name);
    new_ltable->table_link = (*head)->Tlink; // Link new node to the old head of Tlink
    (*head)->Tlink = new_ltable; // Update Tlink to point to the new node

    return SUCCESS;
}
