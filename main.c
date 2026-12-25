/*
Name : Pranav More
Batch id : 26018F_380
Project Name : Inveretd Search
Discription : Inverted Search is a DS project that works like a mini search engine for text files. You give it 
              a set of `.txt` files, and it builds an index of which words appear in which files, and how many times. 
              You can then search any word and instantly see the files that contain it, instead of opening each file one 
              by one. The index can be updated with new files and saved to disk, so it can be reloaded the next time the 
              program runs.
*/


#include"inverted.h"

Slist *head = NULL;
Mainnode_t *hash_table[27] = {NULL};

int main(int argc,char *argv[])
{
    char backup[25];
    int dB_flag = 0;
    int valid_files = 0;
    printf("Enter backup file name to restore your database (0 = first run, nothing to load): ");
    scanf("%24s", backup);
    if (strcmp(backup, "0") != 0)
    {
      if (load_database(hash_table, &head, backup) == SUCCESS)
      {
        dB_flag = 1;
        printf("Database loaded from %s\n", backup);
      }
      else
        printf("Failed to load %s\n", backup);
    }
    if(argc <= 1 && !dB_flag)
    {
        printf("Invalid Input: Enter atleast one file.\n");
        return 0;
    }
    printf("Validating entered files...\n");
    for(int i = 1; i < argc; i++)
    {
        if(validate_file(argv[i]) == FAILURE)
        {
           printf("%s can't be used!!!\n",argv[i]);
           continue; 
        }
        if(check_duplicate(head, argv[i]) == SUCCESS)
        {
           printf("%s is a duplicate file!!!\n", argv[i]);
           continue;
        }
        if(store_file(&head, argv[i]) == FAILURE)
        {
           printf("Failed to store %s\n", argv[i]);
           continue;
        }
        valid_files++;
        if(dB_flag)                  /* database already loaded, so index this file now */
            update_database(hash_table, argv[i]);
    }
    if(valid_files == 0 && !dB_flag)
    {
        printf("Error: none of the entered files can be used. Enter at least one valid, non-empty \".txt\" file.\n");
        return 0;
    }
    int choice;
    do
    {
        printf("=~=~=~=~=~=~ Inverted Search Menu ~=~=~=~=~=~=\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Update Database\n");
        printf("5. Save Database\n");
        printf("6. Exit\n");
        printf("=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            if (ch == EOF)              /* input closed (Ctrl+D), stop instead of looping */
                return 0;
            choice = 0;
        }

        switch(choice)
        {
            case 1:
                    if (dB_flag)
                      printf("Database is already created.\n");
                    else if (create_database(head, hash_table) == SUCCESS)
                    {
                      dB_flag = 1;
                      printf("Database created successfully.\n");
                    }
                    else
                    printf("Failed to create database.\n");
                    break;
            case 2: 
                   if (display_contents(hash_table) == FAILURE)
                   printf("Database is empty, nothing to display!!!\n");
                   break;
            case 3:
            {
                   char check_word[25];
                   printf("Enter the word you want to search : ");
                   scanf("%24s", check_word);
                   if(search_word(hash_table,check_word)== FAILURE)
                   {
                    printf("Sorry the word don't found!!!\n");
                   }
                   break;
            }
            case 4:
            {
                   if (!dB_flag)
                   {
                      printf("Create the database first (option 1)!!!\n");
                      break;
                   }

                   char update_file[25];
                   printf("Enter the file name to update in database: ");
                   scanf("%24s", update_file);

                   if (validate_file(update_file) == FAILURE)
                   {
                     printf("%s can't be used!!!\n", update_file);
                     break;
                   }
                   if (check_duplicate(head, update_file) == SUCCESS)
                   {
                     printf("%s is a duplicate file!!!\n", update_file);
                     break;
                   }
                   if (store_file(&head, update_file) == FAILURE)
                   {
                     printf("Failed to store %s\n", update_file);
                     break;
                   }
                   if (update_database(hash_table, update_file) == SUCCESS)
                   printf("%s contents successfully updated in database.\n", update_file);
                   else
                   printf("Failed to update database with %s\n", update_file);
                   break;
            }
            case 5:
            {
                  if (!dB_flag)
                  {
                    printf("Database is empty, nothing to save.\n");
                    break;
                  }
                  char save_file[20];
                  printf("Enter the filename to save database: ");
                  scanf("%19s", save_file);

                  int len = strlen(save_file);
                  if (len < 5 || strcmp(save_file + len - 4, ".txt") != 0)
                  {
                    printf("Invalid Input: Only \".txt\" files allowed.\n");
                    break;
                  }
                  if (check_duplicate(head, save_file) == SUCCESS)
                  {
                    printf("%s is already an input file, give another name!!!\n", save_file);
                    break;
                  }
                  if (save(hash_table, save_file) == SUCCESS)
                    printf("Database saved in %s\n", save_file);
                  else
                    printf("Failed to save database!!!\n");
                  break;
            }
            case 6:
            printf("Exiting...\n");
            break;
            default:
                printf("Invalid Choice!!! Please enter valid choice...\n");
        }
    } while (choice != 6);

    return 0;
}