
#include "inverted.h"

int update_database(Mainnode_t *hash_table[], char *filename)
{
    FILE *fptr = fopen(filename, "r");
    if (fptr == NULL)
        return FAILURE;

    char word[25];

    while (fscanf(fptr, "%24s", word) == 1)
    {
        if (insert_word(hash_table, word, filename) == FAILURE)
        {
            fclose(fptr);
            return FAILURE;
        }
    }

    fclose(fptr);
    return SUCCESS;
}


int load_database(Mainnode_t *hash_table[], Slist **head, char *backup_name)
{
    FILE *fptr = fopen(backup_name, "r");
    if (fptr == NULL)
    {
        printf("%s file doesn't exsist.\n", backup_name);
        return FAILURE;
    }

    char line[1000];

    /* validation: a saved database file always starts with "#:" */
    if (fgets(line, sizeof(line), fptr) == NULL || strncmp(line, "#:", 2) != 0)
    {
        printf("%s is not a saved database file.\n", backup_name);
        fclose(fptr);
        return FAILURE;
    }
    rewind(fptr);                                /* read again from the top */

    while (fgets(line, sizeof(line), fptr) != NULL)
    {
        if (strncmp(line, "#:", 2) == 0)        /* index line, skip */
            continue;

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0')                     /* blank line, skip */
            continue;

        char *word = strtok(line, ":");          /* word */
        strtok(NULL, ":");                       /* file_count, not needed */
        char *fname = strtok(NULL, ":");         /* first filename */

        if (word == NULL || fname == NULL || strlen(word) >= 25)
        {
            printf("%s is corrupted.\n", backup_name);
            fclose(fptr);
            return FAILURE;
        }

        while (fname != NULL && strcmp(fname, "#") != 0)
        {
            char *wc = strtok(NULL, ":");        /* word_count */
            if (wc == NULL || strlen(fname) >= FILE_NAME_SIZE)
            {
                printf("%s is corrupted.\n", backup_name);
                fclose(fptr);
                return FAILURE;
            }
            int count = atoi(wc);

            for (int k = 0; k < count; k++)
                insert_word(hash_table, word, fname);

            if (check_duplicate(*head, fname) == FAILURE)
                store_file(head, fname);         /* remember this file as indexed */

            fname = strtok(NULL, ":");           /* next filename or "#" */
        }
    }

    fclose(fptr);
    return SUCCESS;
}