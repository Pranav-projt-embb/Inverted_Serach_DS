
#include "inverted.h"

int search_word(Mainnode_t *hash_table[], char given_word[])
{
    int index;

    if (isalpha((unsigned char)given_word[0]))
        index = tolower((unsigned char)given_word[0]) - 'a';
    else
        index = 26;

    /* validation: nothing stored in this index */
    if (hash_table[index] == NULL)
        return FAILURE;

    Mainnode_t *temp = hash_table[index];

    while (temp != NULL)
    {
        if (strcmp(temp->word, given_word) == 0)
        {
            printf("Word \"%s\" is present in %d file(s)\n", given_word, temp->file_count);

            Subnode_t *sub = temp->sublink;
            while (sub != NULL)
            {
                printf("In %s for %d time(s)\n", sub->filename, sub->word_count);
                sub = sub->link;
            }
            return SUCCESS;
        }
        temp = temp->link;
    }

    return FAILURE;     
}