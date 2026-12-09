#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"

Node *create_node(char symbol, int frequency)
{
    if(frequency <= 0)
    {
        return NULL;
    }

    Node *new_node = malloc(sizeof(*new_node));
    if(new_node == NULL)
    {
        return NULL;
    }

    new_node->symbol = symbol;
    new_node->frequency = frequency;
    new_node->right = NULL;
    new_node->left = NULL;

    return new_node;
}

Node *extract_min(Node **nodes, int *size)
{
    if(nodes == NULL || size == NULL || *size <= 0)
    {
        return NULL;
    }

    Node *smaller = nodes[0];
    int index = 0;
    for(int i = 0; i < *size; i++)
    {
        if(nodes[i]->frequency < smaller->frequency)
        {
            smaller = nodes[i];
            index = i;
        }
    }

    nodes[index] = nodes[*size - 1];
    (*size)--;

    return smaller;
}

Node *build_huffman(Node **nodes, int size)
{
    if(nodes == NULL || size <= 0)
    {
        return NULL;
    }

    while(size > 1)
    {
        Node *smaller1 = extract_min(nodes, &size);
        Node *smaller2 = extract_min(nodes, &size);
        int sum_freq = smaller1->frequency + smaller2->frequency;

        Node *new_node = create_node('\0', sum_freq);
        new_node->left = smaller1;
        new_node->right = smaller2;

        nodes[size] = new_node;
        size++;
    }

    return nodes[0];
}

void generate_codes(Node *node, char *code, int depth, char **table)
{
    if(node == NULL)
    {
        return;
    }

    if(node->left == NULL && node->right == NULL)
    {
        if(depth == 0)
        {
            code[0] = '0';
            depth = 1;
        }

        //generate_codes
        unsigned char index = (unsigned char)node->symbol; //<-- Esse valor é o próprio símbolo;

        code[depth] = '\0';
        table[index] = malloc((depth + 1) * sizeof(char)); 

        if(table[index] == NULL)
        {
            return;
        }

        strcpy(table[index], code);


        printf("%c: %s\n", node->symbol, code);
        return;
    }

    code[depth] = '0';
    generate_codes(node->left, code, depth + 1, table);
    code[depth] = '1';
    generate_codes(node->right, code, depth + 1, table);
}

void encode_message(const char *message, char **table)
{
    if(message == NULL || table == NULL)
    {
        return;
    }


    for(int i = 0; message[i] != '\0'; i++)
    {
        unsigned char index = (unsigned char)message[i];

        if(table[index] == NULL)
        {
            printf("Simbolo '%c' nao cadastrado!\n", message[i]);
            return;
        }
    }

    for(int i = 0; message[i] != '\0'; i++)
    {
        unsigned char index = (unsigned char)message[i];
        printf("%s", table[index]);
    }

    printf("\n");

}

void destroy_tree(Node *node)
{
    if(node == NULL)
    {
        return;
    }

    destroy_tree(node->left);
    destroy_tree(node->right);
    free(node);
}

void destroy_table(char **table)
{
    if(table == NULL)
    {
        return;
    }

    for(int i = 0; i < 256; i++)
    {
        free(table[i]);
        table[i] = NULL;
    }

}