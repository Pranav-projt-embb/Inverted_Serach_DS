#ifndef INVERTED_H
#define INVERTED_H
#include<stdio.h>
#include<stdlib.h>
#include<stdarg.h>
#include<string.h>
#include<ctype.h>

#define SUCCESS 1
#define FAILURE 0
#define FILE_NAME_SIZE 50

typedef struct node
{
    char filename[FILE_NAME_SIZE];
    struct node *link;
}Slist;

typedef struct sub_node
{
    int word_count;
    char filename[FILE_NAME_SIZE];
    struct sub_node* link;
}Subnode_t;

typedef struct main_node
{
    int file_count;
    char word[25];
    Subnode_t *sublink;
    struct main_node* link;
}Mainnode_t;

/* defined once in main.c, only declared here */
extern Slist *head;
extern Mainnode_t *hash_table[27];

int validate_file(char *filename);
int check_duplicate(Slist *head, char *filename);
int store_file(Slist **head, char *filename);
int create_database(Slist *head, Mainnode_t *hash_table[]);
int insert_word(Mainnode_t *hash_table[], char *word, char *filename);
int display_contents(Mainnode_t *hash_table[]);
int search_word(Mainnode_t *hash_table[], char given_word[]);
int save(Mainnode_t *hash_table[], char *filename);
int update_database(Mainnode_t *hash_table[], char *filename);
int load_database(Mainnode_t *hash_table[], Slist **head, char *backup_name);


#endif