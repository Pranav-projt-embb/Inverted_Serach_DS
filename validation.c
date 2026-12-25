#include"inverted.h"
int validate_file(char *filename)
{
    int len = strlen(filename);
    if(len >= FILE_NAME_SIZE)
    {
       printf("Invalid Input: %s file name is too long.\n", filename);
       return FAILURE;
    }
    /* name must END with ".txt" */
    if(len < 4 || strcmp(filename + len - 4, ".txt") != 0)
    {
       printf("Invalid Input: Only \".txt\" files allowed.\n");
       return FAILURE;
    }
    if(len == 4)
    {
        printf("Invalid Input: No valid filename.\n");
        return FAILURE;
    }
    FILE *fptr = fopen(filename,"r");
    if(fptr == NULL)
    {
        printf("Invalid Input: %s file doesn't exsist.\n",filename);
        return FAILURE;
    }
    if(fgetc(fptr) == EOF)
    {
       printf("Invalid Input: %s file is empty.\n", filename);
       fclose(fptr);
       return FAILURE;
    }
    fclose(fptr);
    return SUCCESS;
}
int check_duplicate(Slist *head, char *filename)
{
    while(head != NULL)
    {
        if(strcmp(head->filename, filename) == 0)
        {
            return SUCCESS;  // Duplicate found
        }
        head = head->link;
    }

    return FAILURE;  // Not duplicate
}
int store_file(Slist **head, char *filename)
{
    Slist *new = malloc(sizeof(Slist));

    if(new == NULL)
        return FAILURE;

    strcpy(new->filename, filename);
    new->link = NULL;

    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    Slist *temp = *head;

    while(temp->link != NULL)
    {
        temp = temp->link;
    }

    temp->link = new;

    return SUCCESS;
}