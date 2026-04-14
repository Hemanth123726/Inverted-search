#include"inverted_Search.h"

void file_validation_n_file_list(Flist **f_head, char *argv[])
{
    
    int i= 1 , empty ;
    while(argv[i] != NULL)
    {
        empty = isFileEmpty(argv[i]);
        if(empty == FILE_NOTAVAILABLE)
        {
            printf("File : %s is not available\n" , argv[i]);
            printf("Hence we are not adding that file into file linked list\n");
            i++;
            continue;
        }
        else if(empty == FILE_EMPTY)
        {
            printf("File : %s is not having contents\n" , argv[i]);
            printf("Hence we are not adding that file into file linked list\n");
            i++;
            continue;
        }
        else
        {
            int ret_val = to_create_list_of_files(f_head , argv[i]);
            if(ret_val == SUCCESS)
            {
                printf("Successfully inserted the file %s into file linked list\n", argv[i]);
            }
            else if(ret_val == REPEATATION)
            {
                printf("This file %s is repeated , hence we are not adding that file into file linked list\n" ,argv[i]);
            }
            else
            {
                printf("Failure\n");
            }
            i++;
            continue;
        }
    }
}

//check for file availability and file contents
int isFileEmpty(char *filename)
{
    FILE *fptr = fopen(filename, "r");
    if(fptr == NULL)
    {
        if(errno == ENOENT)
        {
            return FILE_NOTAVAILABLE;
        }
        return FILE_NOTAVAILABLE; // For other errors too
    }
    fseek(fptr, 0, SEEK_END);
    int size = ftell(fptr);
    fclose(fptr); 
    if(size == 0)
    {
        return FILE_EMPTY;
    }
    return SUCCESS;
}

int to_create_list_of_files(Flist **f_head, char *name)
{
   
    //check for duplicancy 
    Flist *temp = *f_head;
    while (temp != NULL)
    {
        if (strcmp(temp->file_name, name) == 0)
        {
            return REPEATATION; // File already exists in the list
        }
        temp = temp->link;
    }

    // Create a new file node
    Flist *new_node = malloc(sizeof(Flist));
    if (new_node == NULL)
    {
        return FAILURE;
    }
    strcpy(new_node->file_name, name);
    new_node->link = NULL;

    // Insert at last
    if (*f_head == NULL)
    {
        *f_head = new_node;
    }
    else
    {
        temp = *f_head;
        while (temp->link != NULL)
        {
            temp = temp->link;
        }
        temp->link = new_node;
    }
    return SUCCESS;
    
}