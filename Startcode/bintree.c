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
        TreeNode *newRoot = (TreeNode*) calloc(1, sizeof(TreeNode)); //erstellt neuen Knoten inkl. Speicher
        if(newRoot == 0){
            return NULL;
        }

        size_t *dataCpy = (size_t*) calloc(1, sizeof(dataSize)); //erstellt neuen Speicher für Daten; Falls Fehler wird Knoten wieder freigegeben
        if(dataCpy == NULL){
            free(newRoot);
            return NULL;
        }

        memcpy(dataCpy, data, sizeof(dataSize)); //Kopiert Daten in den neuen Datenspeicher

        newRoot->data; //Hängt Data an, sonst verloren

        if(isDuplicate != 0){
            isDuplicate = 0;
        }

        return newRoot;
    }
}

// Iterates over the tree given by root. Follows the usage of strtok. If tree is NULL, the next entry of the last tree given is returned in ordering direction.
// Use your implementation of a stack to organize the iterator. Push the root node and all left nodes first. On returning the next element,
// push the top node and push all its left nodes.
void *nextTreeData(TreeNode *root)
{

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