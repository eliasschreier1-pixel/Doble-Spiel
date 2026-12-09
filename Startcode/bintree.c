#include <string.h>
#include "stack.h"
#include "bintree.h"

//TODO: binären Suchbaum implementieren
/*  * `addToTree`: fügt ein neues Element in den Baum ein (rekursiv),
    * `clearTree`: gibt den gesamten Baum frei (rekursiv),
    * `treeSize`: zählt die Knoten im Baum (rekursiv),
    * `nextTreeData`: Traversierung mit Hilfe des zuvor implementierten Stacks. */

// Adds a copy of data's pointer destination to the tree using compareFct for ordering. Accepts duplicates
// if isDuplicate is NULL, otherwise ignores duplicates and sets isDuplicate to 1 (or to 0 if a new entry is added).
TreeNode *addToTree(TreeNode *root, const void *data, size_t dataSize, CompareFctType compareFct, int *isDuplicate)
{
    if(root == NULL)
    {
        TreeNode *newNode = calloc(1, sizeof(TreeNode)); //erstellt neuen Knoten inkl. Speicher
        if(newNode == NULL){
            return NULL;
        }

        void *dataCpy = calloc(1, dataSize); //erstellt neuen Speicher für Daten; Falls Fehler wird Knoten wieder freigegeben
        if(dataCpy == NULL){
            free(newNode);
            return NULL;
        }

        memcpy(dataCpy, data, dataSize); //Kopiert Daten in den neuen Datenspeicher

        newNode->data = dataCpy; //Hängt Data an, sonst verloren

        if(isDuplicate != NULL){
            *isDuplicate = 0;
        }

        return newNode;
    }

    int cmp = compareFct(data, root->data);
    if(cmp < 0)
    {
        root->left = addToTree(root->left, data, dataSize, compareFct, isDuplicate);
    }
    else if (cmp > 0)
    {
        root->right = addToTree(root->right, data, dataSize, compareFct, isDuplicate);
    }
    else
    {
        if(isDuplicate != NULL){
            *isDuplicate = 1;
        }
    }
    return root;
}

// Iterates over the tree given by root. Follows the usage of strtok. If tree is NULL, the next entry of the last tree given is returned in ordering direction.
// Use your implementation of a stack to organize the iterator. Push the root node and all left nodes first. On returning the next element,
// push the top node and push all its left nodes.

static StackNode *pushLeft(StackNode *stack, TreeNode *node)
{
    while(node != NULL)
    {
        stack = push(stack, node);

        node = node->left;
    }
    return stack;
}


void *nextTreeData(TreeNode *root)
{
    static StackNode *stack = NULL;

    if(root != NULL)
    {
        clearStack(stack);
        stack = NULL;

        stack = pushLeft(stack, root);
    }

    if(stack == NULL){
        return NULL;
    }

    TreeNode* node = top(stack);

    stack = pop(stack);

    stack = pushLeft(stack, node->right);

    return node->data;

}

// Releases all memory resources (including data copies).
void clearTree(TreeNode *root)
{
    if(root == NULL){ //Leert erst linke, dann rechte Seite. Leert Daten. Löscht Knoten ZUM SCHLUSS
        return;
    }
    clearTree(root->left); 
    clearTree(root->right);
    free(root->data);
    free(root);
}

// Returns the number of entries in the tree given by root.
unsigned int treeSize(const TreeNode *root)
{
    if(root == NULL) //Zählt immer den Knoten selbst + rechter Strang + linker Strang
    {
        return 0;
    }
    return (1 + treeSize(root->left) + treeSize(root->right));
}