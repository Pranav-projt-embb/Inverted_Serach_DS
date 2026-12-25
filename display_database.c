#include <stdio.h>
#include "inverted.h"

int display_contents(Mainnode_t *hash_table[])
{
    /* check empty database first */
    int empty = 1;
    for (int i = 0; i < 27; i++)
    {
        if (hash_table[i] != NULL)
        {
            empty = 0;
            break;
        }
    }
    if (empty)
        return FAILURE;

    char buf[12];

    printf("=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");
    printf("%-7s%-11s%-15s%-11s%s\n", "Index", "FileCount", "Word", "WordCount", "FileName");
    printf("=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");

    for (int i = 0; i < 27; i++)
    {
        Mainnode_t *temp = hash_table[i];
        while (temp != NULL)
        {
            snprintf(buf, sizeof(buf), "[%d]", i);
            printf("%-7s", buf);

            snprintf(buf, sizeof(buf), "[%d]", temp->file_count);
            printf("%-11s%-15s", buf, temp->word);

            Subnode_t *sub_temp = temp->sublink;
            while (sub_temp != NULL)
            {
                snprintf(buf, sizeof(buf), "[%d]", sub_temp->word_count);
                printf("%-11s%-22s", buf, sub_temp->filename);
                sub_temp = sub_temp->link;
            }
            printf("\n");
            temp = temp->link;
        }
    }
    printf("=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");
    return SUCCESS;
}