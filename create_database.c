
#include "inverted.h"

/* a-z -> 0 to 25, anything else (number/special char) -> 26 */
static int get_index(char *word)
{
    if (isalpha((unsigned char)word[0]))
        return tolower((unsigned char)word[0]) - 'a';
    return 26;
}

/* create one subnode: word seen once in this file */
static Subnode_t *create_subnode(char *filename)
{
    Subnode_t *newsub = malloc(sizeof(Subnode_t));
    if (newsub == NULL)
        return NULL;

    newsub->word_count = 1;
    strcpy(newsub->filename, filename);
    newsub->link = NULL;
    return newsub;
}

/* create one mainnode along with its first subnode, and link them */
static Mainnode_t *create_mainnode(char *word, char *filename)
{
    Mainnode_t *newmain = malloc(sizeof(Mainnode_t));
    if (newmain == NULL)
        return NULL;

    Subnode_t *newsub = create_subnode(filename);
    if (newsub == NULL)
    {
        free(newmain);
        return NULL;
    }

    newmain->file_count = 1;
    strcpy(newmain->word, word);
    newmain->sublink = newsub;      /* link mainnode -> subnode */
    newmain->link = NULL;
    return newmain;
}

/* put one word (from one file) into the hash table */
int insert_word(Mainnode_t *hash_table[], char *word, char *filename)
{
    int index = get_index(word);

    /* case 1: first word in this index */
    if (hash_table[index] == NULL)
    {
        hash_table[index] = create_mainnode(word, filename);
        if (hash_table[index] == NULL)
            return FAILURE;
        return SUCCESS;
    }

    /* case 2: index already has words, traverse mainnodes */
    Mainnode_t *temp = hash_table[index];
    Mainnode_t *prev = NULL;

    while (temp != NULL)
    {
        if (strcmp(temp->word, word) == 0)
        {
            /* word is present, now traverse subnodes */
            Subnode_t *sub = temp->sublink;
            Subnode_t *subprev = NULL;

            while (sub != NULL)
            {
                if (strcmp(sub->filename, filename) == 0)
                {
                    sub->word_count++;      /* same word, same file */
                    return SUCCESS;
                }
                subprev = sub;
                sub = sub->link;
            }

            /* same word, but a new file: add subnode at last */
            Subnode_t *newsub = create_subnode(filename);
            if (newsub == NULL)
                return FAILURE;

            subprev->link = newsub;
            temp->file_count++;
            return SUCCESS;
        }
        prev = temp;
        temp = temp->link;
    }

    /* word not present: add new mainnode at last */
    Mainnode_t *newmain = create_mainnode(word, filename);
    if (newmain == NULL)
        return FAILURE;

    prev->link = newmain;
    return SUCCESS;
}

/* read every file in the file list and build the database */
int create_database(Slist *head, Mainnode_t *hash_table[])
{
    Slist *temp_file = head;
    char word[25];

    while (temp_file != NULL)
    {
        FILE *fptr = fopen(temp_file->filename, "r");
        if (fptr == NULL)
        {
            printf("Unable to open %s\n", temp_file->filename);
            temp_file = temp_file->link;
            continue;
        }

        while (fscanf(fptr, "%24s", word) == 1)
        {
            if (insert_word(hash_table, word, temp_file->filename) == FAILURE)
            {
                fclose(fptr);
                return FAILURE;
            }
        }

        fclose(fptr);
        temp_file = temp_file->link;
    }
    return SUCCESS;
}