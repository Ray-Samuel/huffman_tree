#include <stdio.h>
#include <stdlib.h>
#include "tree.h"

int main()
{
    int size;
    char symbol;
    int frequency;

    char code[256];
    char *table[256] = {NULL};

    char message[1024];

    system("clear");
    printf("=== ÁRVORE DE HUFFMAN ===\n");
    printf("Digite a quantidade de simbolos: ");
    scanf("%d", &size);

    Node **nodes = malloc(size * sizeof(*nodes));
    if(nodes == NULL)
    {
        return 1;
    }

    for(int populate = size; populate > 0; populate--)
    {
        printf("Digite o símbolo: ");
        scanf(" %c", &symbol);
        printf("Digite a frequência do símbolo: ");
        scanf("%d", &frequency);

        Node *new_node = create_node(symbol, frequency);
        nodes[populate - 1] = new_node;
    }

    Node *root = build_huffman(nodes, size);
    generate_codes(root, code, 0, table);

    printf("Digite uma mensagem: ");
    scanf("%1023s", message);

    encode_message(message, table);

    destroy_tree(root);
    destroy_table(table);
    free(nodes);

}