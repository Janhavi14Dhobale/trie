#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ALPHABET_SIZE 26

struct TrieNode {
    struct TrieNode* children[ALPHABET_SIZE];
    bool isEndOfWord;
};

struct TrieNode* createNode() {
    struct TrieNode* node = (struct TrieNode*)malloc(sizeof(struct TrieNode));
    node->isEndOfWord = false;

    for (int i = 0; i < ALPHABET_SIZE; i++)
        node->children[i] = NULL;

    return node;
}

void insert(struct TrieNode* root, const char* key) {
    struct TrieNode* crawl = root;

    for (int i = 0; key[i] != '\0'; i++) {
        int index = key[i] - 'a';

        if (crawl->children[index] == NULL)
            crawl->children[index] = createNode();

        crawl = crawl->children[index];
    }

    crawl->isEndOfWord = true;
}

bool search(struct TrieNode* root, const char* key) {
    struct TrieNode* crawl = root;

    for (int i = 0; key[i] != '\0'; i++) {
        int index = key[i] - 'a';

        if (crawl->children[index] == NULL)
            return false;

        crawl = crawl->children[index];
    }

    return crawl->isEndOfWord;
}

int main() {
    struct TrieNode* root = createNode();

    int n;
    printf("Enter number of words to insert: ");
    scanf("%d", &n);

    printf("Enter words (lowercase):\n");
    for (int i = 0; i < n; i++) {
        char word[50];
        scanf("%s", word);
        insert(root, word);
    }

    char key[50];
    printf("Enter word to search: ");
    scanf("%s", key);

    if (search(root, key))
        printf("Found\n");
    else
        printf("Not Found\n");

    return 0;
}

