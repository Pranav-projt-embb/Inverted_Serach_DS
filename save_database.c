#include <stdio.h>
#include "inverted.h"

int save(Mainnode_t *hash_table[], char *filename)
{
    FILE *fptr = fopen(filename, "w");
    if (fptr == NULL)
        return FAILURE;

    for (int i = 0; i < 27; i++)
    {
        Mainnode_t *temp = hash_table[i];

        if (temp == NULL)               /* skip empty index */
            continue;

        fprintf(fptr, "#:%d\n", i);

        while (temp != NULL)
        {
            fprintf(fptr, "%s:%d:", temp->word, temp->file_count);

            Subnode_t *sub = temp->sublink;
            while (sub != NULL)
            {
                fprintf(fptr, "%s:%d:", sub->filename, sub->word_count);
                sub = sub->link;
            }
            fprintf(fptr, "#\n");

            temp = temp->link;
        }
    }

    fclose(fptr);
    return SUCCESS;
}