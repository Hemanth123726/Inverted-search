#include "inverted_Search.h"

int update_database( Wlist *head[], Flist **f_head)
{
    char file_name[FNAME_SIZE];
    //prompt the user for new file 

    printf("Enter the new file name to update database: \n");
    scanf("%s" , file_name); 

    // Validate the filename and add to file linked list
    int empty = isFileEmpty(file_name);
    if (empty == FILE_NOTAVAILABLE)
    {
        printf("File : %s is not available. Cannot update database.\n", file_name);
        return FAILURE;
    }
    else if (empty == FILE_EMPTY)
    {
        printf("File : %s is empty. Cannot update database.\n", file_name);
        return FAILURE;
    }
    else
    {
        // Check for duplicacy before adding to the file list
        Flist *temp_fhead = *f_head;
        while (temp_fhead != NULL) {
            if (strcmp(temp_fhead->file_name, file_name) == 0) {
                printf("File %s is already in the database. No update needed.\n", file_name);
                return REPEATATION; // Indicate that file is already present
            }
            temp_fhead = temp_fhead->link;
        }

        // Add the new file to the file linked list
        int ret_val = to_create_list_of_files(f_head, file_name);
        if (ret_val == SUCCESS)
        {
            printf("Successfully added file %s to the file linked list.\n", file_name);
            // Now, create the database entries for ONLY this new file
            // We need to find the newly added file node and pass it to create_database
            Flist *newly_added_file_node = *f_head;
            while(newly_added_file_node != NULL && strcmp(newly_added_file_node->file_name, file_name) != 0) {
                newly_added_file_node = newly_added_file_node->link;
            }
            if (newly_added_file_node != NULL) {
                create_database(newly_added_file_node, head); // Pass only the new file node
                printf("Database updated with contents of %s.\n", file_name);
                return SUCCESS;
            } else {
                printf("Error: Could not find the newly added file in the list.\n");
                return FAILURE;
            }
        }
        else if (ret_val == REPEATATION)
        {
            printf("This file %s is already present in the file list. Cannot update.\n", file_name);
            return REPEATATION;
        }
        else
        {
            printf("Failed to add file %s to the file linked list.\n", file_name);
            return FAILURE;
        }
    }
}