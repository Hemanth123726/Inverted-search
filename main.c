#include "inverted_Search.h"

int main(int argc, char *argv[]) {
    system("clear");
    
    // Initialize head pointers
    Wlist *head[27] = {NULL};
    Flist *f_head = NULL;

    // Input validation
    if(argc <= 1) {
        printf("Enter the valid no. arguments\n");
        printf("./Slist.exe file1.txt file2.txt ....or\n./a.out file1.txt file2.txt....\n");
        return 0;
    }    

    // Create file linked list
    file_validation_n_file_list(&f_head, argv);

    if(f_head == NULL) {
        printf("No files are added to file linked list\n");
        printf("Hence process got terminated\n");
        return 1;
    }

    int choice;
    char word[WORD_SIZE];

    while(1) {  // Loop until user chooses to exit
        printf("\nSelect your choice among following options:\n");
        printf("1. Create DATABASE\n");
        printf("2. Display Database\n");
        printf("3. Update DATABASE\n");
        printf("4. Search\n");
        printf("5. Save Database\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if(scanf("%d", &choice) != 1) {  // Check if input is valid
            printf("Invalid input. Please enter a number.\n");
            while(getchar() != '\n');  // Clear input buffer
            continue;
        }

        switch(choice) {
            case 1: 
                create_database(f_head, head);
                printf("Database is created successfully");
                break;

            case 2: 
                display_database(head);
                break;

            case 3: 
                update_database(head, &f_head);
                break;

            case 4: 
                printf("Enter the word to search: ");
                scanf("%14s", word);  
                int index = tolower(word[0]) - 'a';  
                if(index < 0 || index > 25) index = 26;  // Handle non-alphabet
                search(head[index], word); 
                break;

            case 5: 
                save_database(head);
                break;

            case 6:
                printf("Exiting program...\n");
                cleanup_flist(&f_head);          
                cleanup_database(head); 
                return 0;

            default:
                printf("Invalid choice. Please select a valid option (1-6).\n");
                break;
        }
    }
    return 0;
}