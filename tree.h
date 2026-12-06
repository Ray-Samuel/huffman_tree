#include <stdlib.h>

typedef struct Node
{
    char symbol;
    int frequency;

    struct Node *right;
    struct Node *left;

}Node;

//base
Node *create_node(char symbol, int frequency);
Node *extract_min(Node **nodes, int *size);
Node *build_huffman(Node **nodes, int size);

void generate_codes(Node *root, char *code, int depth, char **table);
void encode_message(const char *message, char **table);
void destroy_tree(Node *node);
void destroy_table(char **table);