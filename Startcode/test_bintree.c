#include <stdio.h>
#include <stdlib.h>
#include "bintree.h"
#include "unity.h"

#define ASSERT_STILL_ZERO(var) TEST_ASSERT_EQUAL_INT(0, (var))

static int compareInts(const void *a, const void *b)
{
    const int *numA = (const int *)a;
    const int *numB = (const int *)b;
    
    if(*numA< *numB)
    {
        return -1;
    }
    else if(*numA > *numB)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

void test_treeSizeOfEmptyTreeIsZero(void)
{
    TEST_ASSERT_EQUAL_UINT32(0, treeSize(NULL));
}

void test_addToTreeIncreasesSize(void)
{
    int values[] = {10, 5, 15, 3};
    TreeNode *root = NULL;
    int isDup = -1;

    for(int i = 0; i < 4; i++)
    {
        root = addToTree(root, &values[i], sizeof(int), compareInts, &isDup);

        ASSERT_STILL_ZERO(isDup);
    }
   
    TEST_ASSERT_EQUAL_UINT32(4, treeSize(root));

    clearTree(root);
}

void test_addDuplicatedNumberToTreeDoesNotIncreasesSize(void)
{
    int values[] = {10, 5, 15, 5};
    TreeNode *root = NULL;
    int isDup = -1;

    for(int i = 0; i < 4; i++)
    {
        root = addToTree(root, &values[i], sizeof(int), compareInts, &isDup);

        if(i<3){
            ASSERT_STILL_ZERO(isDup);
        }
        else{
            TEST_ASSERT_EQUAL_UINT32(1 ,isDup);
        }
    }
   
    TEST_ASSERT_EQUAL_UINT32(3, treeSize(root));

    clearTree(root);
}

void test_NumbersSortedTreeIsCorrect(void)
{
    int values[] = {10, 5, 15, 3};
    TreeNode *root = NULL;

    for(int i = 0; i < 4; i++)
    {
        root = addToTree(root, &values[i], sizeof(int), compareInts, NULL);
    }

    TEST_ASSERT_EQUAL_INT(3, *(int*)nextTreeData(root));
    TEST_ASSERT_EQUAL_INT(5, *(int*)nextTreeData(NULL));
    TEST_ASSERT_EQUAL_INT(10, *(int*)nextTreeData(NULL));
    TEST_ASSERT_EQUAL_INT(15, *(int*)nextTreeData(NULL));
    
    TEST_ASSERT_NULL(nextTreeData(NULL));

    clearTree(root);
}

void setUp(void) {}
void tearDown(void) {}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_treeSizeOfEmptyTreeIsZero);
    RUN_TEST(test_addToTreeIncreasesSize);
    RUN_TEST(test_addDuplicatedNumberToTreeDoesNotIncreasesSize);
    RUN_TEST(test_NumbersSortedTreeIsCorrect);
    
     return UNITY_END();
}